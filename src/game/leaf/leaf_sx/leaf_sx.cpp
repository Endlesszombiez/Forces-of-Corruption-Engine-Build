#include "game/leaf/leaf_ad/leaf_api_ad.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include "game/datapack/dp_b/gui_data_pack.hpp"
#include "game/gameobject/game_object.hpp"
#include "game/leaf/leaf_jr/leaf_api_jr.hpp"
#include "game/camera/tactical_runtime.hpp"
#include "game/config/game_constants.hpp"
#include "game/story/name_registry.hpp"
#include "game/foundation/property_registry.hpp"
#include "game/events/queue.hpp"
#include "game/events/ev_d/frame_info_event.hpp"
#include <new>
#include "game/foundation/math_runtime.hpp"
#include "game/render/shader_quality.hpp"
#include "game/profile/player_profile.hpp"
#include "game/render/terrain_overlay.hpp"
#include "game/render/terrain_spline.hpp"
#include "game/render/terrain_ribbon.hpp"
#include "game/render/terrain_decal_tasks.hpp"
#include "game/render/terrain_shadow_resources.hpp"
#include "game/statics/tiny_templates.hpp"
#include "game/render/primitive_topology.hpp"
#include "game/render/render_statistics.hpp"
#include "game/net/packet_filter.hpp"
// Leaf sx: recovered container and rendering routines. Original names unknown unless noted.
#include "leaf_api_sx.hpp"
#include "game/leaf/leaf_ir/leaf_api_ir.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_ca/leaf_api_ca.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/leaf/leaf_oz/leaf_api_oz.hpp"
#include "game/leaf/leaf_ra/leaf_api_ra.hpp"
#include "game/leaf/leaf_rd/leaf_api_rd.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_rv/leaf_api_rv.hpp"
#include "game/leaf/leaf_sl/leaf_api_sl.hpp"
#include "game/leaf/leaf_sk/leaf_api_sk.hpp"
#include "game/leaf/leaf_sq/leaf_api_sq.hpp"
#include "game/leaf/leaf_so/leaf_api_so.hpp"
#include "game/leaf/leaf_sj/leaf_api_sj.hpp"
#include "game/leaf/leaf_pv/leaf_api_pv.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_sf/leaf_api_sf.hpp"
#include "game/leaf/leaf_os/leaf_api_os.hpp"
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include "game/leaf/leaf_kq/leaf_api_kq.hpp"
#include "game/leaf/leaf_sd/leaf_api_sd.hpp"
#include "game/leaf/leaf_bq/leaf_api_bq.hpp"
#include "game/leaf/leaf_cf/leaf_api_cf.hpp"
#include "game/leaf/leaf_bi/leaf_api_bi.hpp"
#include "game/leaf/leaf_ly/leaf_api_ly.hpp"
#include "game/leaf/leaf_mf/leaf_api_mf.hpp"
#include "game/leaf/leaf_ms/leaf_api_ms.hpp"
#include "game/leaf/leaf_na/leaf_api_na.hpp"
#include "game/leaf/leaf_sc/leaf_api_sc.hpp"
#include "game/gameobject/go_c/go_c.hpp"
#include <Windows.h>
#include <cmath>
#include <cstring>
#include "game/factions/database_runtime.hpp"
#include <xmmintrin.h>

namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
// Trivially copied vector elements, identified by the copy widths and strides.
struct Record16 { std::uint32_t Words[4]; }; FIELD(Record16,Words,0); static_assert(sizeof(Record16)==16);
struct Record24 { std::uint32_t Words[4]; std::uint64_t Tail; }; FIELD(Record24,Words,0); FIELD(Record24,Tail,16); static_assert(sizeof(Record24)==24);
struct Record12 { std::uint32_t Words[3]; }; FIELD(Record12,Words,0); static_assert(sizeof(Record12)==12);
// Texture/shader binding: two intrusive references around a dword selector.
struct Binding { void* Texture; std::uint32_t Value; std::uint32_t Padding; void* Shader; };
FIELD(Binding,Texture,0); FIELD(Binding,Value,8); FIELD(Binding,Shader,16); static_assert(sizeof(Binding)==24);
template<class Fn> Fn Slot(void* object,std::size_t slot) { return (*static_cast<Fn**>(object))[slot]; }
// IRefCountClass / RefCountClass slots 0/1: 0x1401f92b0 and
// 0x1401f92c0 both return uint32 and read only RCX. Binding record
// receivers are the alTexture / effect references identified in leaf_oz.
void Add_Reference(void* p) { if(p) Slot<std::uint32_t(*)(void*)>(p,0)(p); }
void Release_Reference(void* p) { if(p) Slot<std::uint32_t(*)(void*)>(p,1)(p); }
void Destroy_Bindings(Binding* first,Binding* last) { for(;first!=last;++first) { Release_Reference(first->Shader); Release_Reference(first->Texture); } }
std::uint64_t Growth(std::uint64_t capacity,std::uint64_t required,std::uint64_t maximum,bool saturate) {
    if(capacity>maximum-(capacity>>1)) { if(saturate) return maximum; leaf::Throw_Bad_Array_New_Length_Entry(); }
    const auto grown=capacity+(capacity>>1);
    const auto result=grown<required?required:grown;
    if(result>maximum) leaf::Throw_Bad_Array_New_Length_Entry();
    return result;
}
template<class T> T* Insert_Trivial(void* self,void* position,const void* value,bool saturate) {
    auto* v=static_cast<game_stl::Vector<T>*>(self); auto* pos=static_cast<T*>(position);
    const auto index=pos-v->First; const auto size=v->size(); constexpr auto maximum=UINT64_MAX/sizeof(T);
    if(size==maximum) leaf::Throw_Container_Length_RX();
    const auto capacity=Growth(v->capacity(),size+1,maximum,saturate);
    T* data;
    if constexpr(sizeof(T)==4) data=static_cast<T*>(leaf::Allocate_Count_Dwords_IY(self,capacity));
    else data=static_cast<T*>(game_stl::Allocate_Bytes(capacity*sizeof(T)));
    T* inserted=data+index; *inserted=*static_cast<const T*>(value);
    if(pos==v->Last) std::memmove(data,v->First,static_cast<std::size_t>(v->Last-v->First)*sizeof(T));
    else { std::memmove(data,v->First,static_cast<std::size_t>(pos-v->First)*sizeof(T)); std::memmove(inserted+1,pos,static_cast<std::size_t>(v->Last-pos)*sizeof(T)); }
    if(v->First) game_stl::Deallocate_Bytes(v->First,v->capacity()*sizeof(T));
    v->First=data; v->Last=data+size+1; v->End=data+capacity; return inserted;
}
// Cached linked lists: head +0, count +0x20, cached index +0x28, cached node +0x30.
struct Link { void* Unused; Link* Next; void* Unused10; void* Interior; }; FIELD(Link,Next,8); FIELD(Link,Interior,24);
struct CachedList { Link* Head; std::uint8_t Pad08[0x18]; std::uint32_t Count; std::uint8_t Pad24[4]; std::int32_t Index; std::uint8_t Pad2c[4]; Link* Current; };
FIELD(CachedList,Head,0); FIELD(CachedList,Count,0x20); FIELD(CachedList,Index,0x28); FIELD(CachedList,Current,0x30);
struct InteriorObject { std::uint8_t Prefix[0x10]; std::uint8_t Interior[1]; }; FIELD(InteriorObject,Interior,0x10);
void* List_Element(CachedList& list,std::uint32_t index) {
    if(index==static_cast<std::uint32_t>(list.Index)+1) { list.Index=static_cast<std::int32_t>(index); list.Current=list.Current->Next; }
    else if(index!=static_cast<std::uint32_t>(list.Index)) { list.Current=list.Head; list.Index=0; for(std::int32_t i=0;i<static_cast<std::int32_t>(index);++i) { list.Current=list.Current->Next; list.Index=i+1; } }
    return list.Current->Interior?reinterpret_cast<InteriorObject*>(static_cast<std::uint8_t*>(list.Current->Interior)-offsetof(InteriorObject,Interior)):nullptr;
}
struct RenderLists { std::uint8_t Pad[0x180]; CachedList Splines; std::uint8_t Pad1b8[0x10]; CachedList Ribbons; };
FIELD(RenderLists,Splines,0x180); FIELD(RenderLists,Ribbons,0x1c8);
struct ListOwner { void* Unused; RenderLists* Lists; }; FIELD(ListOwner,Lists,8);
struct RenderSelector { std::uint8_t Pad[0x68]; void* Owner; std::int32_t Mode; }; FIELD(RenderSelector,Owner,0x68); FIELD(RenderSelector,Mode,0x70);
struct Ribbon { std::uint8_t Pad[0x140]; std::uint8_t Active; }; FIELD(Ribbon,Active,0x140);
struct KeyFrame { std::uint8_t Pad[0x44]; float Rise,Fall; std::uint8_t Pad4c[4]; std::uint8_t Reverse; }; FIELD(KeyFrame,Rise,0x44); FIELD(KeyFrame,Fall,0x48); FIELD(KeyFrame,Reverse,0x50);
// Line billboard record: six Y/Z vertices, sign at +0x70; exact 0x74-byte copy.
struct LineRecord { float Distance,Time,Size[2],Color[4]; std::uint32_t Packed; std::int32_t Frame; float Vertices[6][3]; std::int32_t Sign; };
FIELD(LineRecord,Distance,0); FIELD(LineRecord,Time,4); FIELD(LineRecord,Size,8); FIELD(LineRecord,Color,0x10); FIELD(LineRecord,Packed,0x20); FIELD(LineRecord,Frame,0x24); FIELD(LineRecord,Vertices,0x28); FIELD(LineRecord,Sign,0x70); static_assert(sizeof(LineRecord)==0x74);
struct LineOwner { std::uint8_t Pad[0xcc]; float Start[3],Finish[3]; std::uint8_t Pade4[0x86c]; game_stl::Vector<LineRecord> Lines; };
FIELD(LineOwner,Start,0xcc); FIELD(LineOwner,Finish,0xd8); FIELD(LineOwner,Lines,0x950);
struct NamePair { game_stl::String Name,Text; std::uint32_t Value; std::uint32_t Pad; }; FIELD(NamePair,Name,0); FIELD(NamePair,Text,0x20); FIELD(NamePair,Value,0x40); static_assert(sizeof(NamePair)==0x48);
#undef FIELD
}
namespace leaf {
void* Insert_Qword_SX(void* self,void* pos,const void* value) { return Insert_Trivial<std::uint64_t>(self,pos,value,false); }
REIMPL_REPLACE(0x140144760,leaf::Insert_Qword_SX);
void* Insert_Record16_SX(void* self,void* pos,const void* value) { return Insert_Trivial<Record16>(self,pos,value,false); }
REIMPL_REPLACE(0x1403f3190,leaf::Insert_Record16_SX);

void* Insert_Record24_SX(void* self,void* position,const void* value) {
    auto* v=static_cast<game_stl::Vector<Record24>*>(self); auto* pos=static_cast<Record24*>(position); const auto index=pos-v->First; const auto size=v->size();
    if(size==0xaaaaaaaaaaaaaaaULL) Throw_Container_Length_RX();
    const auto capacity=Growth(v->capacity(),size+1,0xaaaaaaaaaaaaaaaULL,true);
    auto* data=static_cast<Record24*>(statics::Allocate<0x18>(self,capacity));
    auto* inserted=data+index; *inserted=*static_cast<const Record24*>(value);
    auto* out=data; auto* stop=pos==v->Last?v->Last:pos;
    for(auto* in=v->First;in!=stop;++in,++out) *out=*in;
    if(pos!=v->Last) { out=inserted+1; for(auto* in=pos;in!=v->Last;++in,++out) *out=*in; }
    statics::Change_Vector_Array<0x18>(reinterpret_cast<std::uint8_t**>(self),reinterpret_cast<std::uint8_t*>(data),size+1,capacity); return inserted;
}
REIMPL_REPLACE(0x1404b54f0,leaf::Insert_Record24_SX);
void Grow_Zeroed_Words_SX(void* self,std::uint64_t count) {
    auto* v=static_cast<game_stl::Vector<std::uint16_t>*>(self); if(count>0x7fffffffffffffffULL) Throw_Container_Length_RX();
    const auto size=v->size(); const auto capacity=Growth(v->capacity(),count,0x7fffffffffffffffULL,false);
    auto* data=static_cast<std::uint16_t*>(game_stl::Allocate_Bytes(capacity*2));
    std::memset(data+size,0,static_cast<std::size_t>(count-size)*2); std::memmove(data,v->First,static_cast<std::size_t>(size)*2);
    if(v->First) game_stl::Deallocate_Bytes(v->First,v->capacity()*2);
    v->First=data; v->Last=data+count; v->End=data+capacity;
}
REIMPL_REPLACE(0x140147ab0,leaf::Grow_Zeroed_Words_SX);
void Reset_Dword_Capacity_SX(void* self,std::uint64_t count) {
    auto* v=static_cast<game_stl::Vector<std::uint32_t>*>(self); if(count>0x3fffffffffffffffULL) Throw_Container_Length_RX();
    const auto capacity=Growth(v->capacity(),count,0x3fffffffffffffffULL,true);
    if(v->First) game_stl::Free_Storage(v);
    auto* data=static_cast<std::uint32_t*>(game_stl::Allocate_Bytes(capacity*4)); v->First=data; v->Last=data; v->End=data+capacity;
}
REIMPL_REPLACE(0x140216930,leaf::Reset_Dword_Capacity_SX);
void Reset_Record12_Capacity_SX(void* self,std::uint64_t count) {
    auto* v=static_cast<game_stl::Vector<Record12>*>(self); if(count>0x1555555555555555ULL) Throw_Container_Length_RX();
    const auto capacity=Growth(v->capacity(),count,0x1555555555555555ULL,true);
    if(v->First) game_stl::Free_Storage(v);
    auto* data=static_cast<Record12*>(statics::Allocate<0xc>(self,capacity)); v->First=data; v->Last=data; v->End=data+capacity;
}
REIMPL_REPLACE(0x1402cb530,leaf::Reset_Record12_Capacity_SX);
void* Grow_String_Fill_SX(void* self,std::uint64_t extra,std::uintptr_t /*unused*/,std::uint64_t count,char ch) {
    auto* s=static_cast<game_stl::String*>(self); const auto size=s->Size,oldCapacity=s->Capacity;
    if(extra>0x7fffffffffffffffULL-size) Throw_Vector_Too_Long_RW();
    const auto requested=size+extra; auto capacity=std::uint64_t{0x7fffffffffffffffULL};
    if((requested|15)<=capacity && oldCapacity<=capacity-(oldCapacity>>1)) { capacity=requested|15; const auto grown=oldCapacity+(oldCapacity>>1); if(capacity<grown) capacity=grown; }
    auto* data=static_cast<char*>(game_stl::Allocate_Bytes(capacity+1)); s->Size=requested; s->Capacity=capacity;
    const char* old=oldCapacity<16?s->Buffer:s->Pointer;
    std::memmove(data,old,static_cast<std::size_t>(size)); std::memset(data+size,ch,static_cast<std::size_t>(count)); data[size+count]=0;
    if(oldCapacity>=16) game_stl::Deallocate_Bytes(s->Pointer,oldCapacity+1);
    s->Pointer=data; return self;
}
REIMPL_REPLACE(0x140057b80,leaf::Grow_String_Fill_SX);
void* Append_Wide_Fill_SX(void* self,std::uint64_t count,std::uint16_t ch) {
    auto* s=static_cast<game_stl::WString*>(self); const auto size=s->Size,oldCapacity=s->Capacity;
    if(count<=oldCapacity-size) { s->Size=size+count; auto* data=oldCapacity<8?s->Buffer:s->Pointer; for(std::uint64_t i=0;i<count;++i) data[size+i]=static_cast<wchar_t>(ch); data[size+count]=0; }
    else {
        constexpr auto maximum=0x7ffffffffffffffeULL; if(count>maximum-size) Throw_Vector_Too_Long_RW();
        const auto requested=size+count; std::uint64_t capacity=maximum;
        if((requested|7)<=maximum && oldCapacity<=maximum-(oldCapacity>>1)) { capacity=requested|7; const auto grown=oldCapacity+(oldCapacity>>1); if(capacity<grown) capacity=grown; }
        auto* data=static_cast<wchar_t*>(Allocate_Count_Wchars_IY(self,capacity+1)); s->Capacity=capacity; s->Size=requested;
        const auto* old=oldCapacity<8?s->Buffer:s->Pointer; std::memmove(data,old,static_cast<std::size_t>(size)*2);
        for(std::uint64_t i=0;i<count;++i) data[size+i]=static_cast<wchar_t>(ch); data[requested]=0;
        if(oldCapacity>=8) game_stl::Deallocate_Bytes(s->Pointer,oldCapacity*2+2); s->Pointer=data;
    }
    return self;
}
REIMPL_REPLACE(0x1402015c0,leaf::Append_Wide_Fill_SX);
void* Insert_Binding_SX(void* self,void* position,const void* value) {
    auto* v=static_cast<game_stl::Vector<Binding>*>(self); auto* pos=static_cast<Binding*>(position); const auto index=pos-v->First; const auto size=v->size();
    if(size==0xaaaaaaaaaaaaaaaULL) Throw_Container_Length_RX();
    const auto capacity=Growth(v->capacity(),size+1,0xaaaaaaaaaaaaaaaULL,false);
    auto* data=static_cast<Binding*>(game_stl::Allocate_Bytes(capacity*24)); auto* inserted=data+index;
    Binding* cleanupFirst=inserted+1; Binding* cleanupLast=inserted+1;
    // 0x1407e2ec0: protected state begins before constructing the inserted binding.
    // Its range changes to [inserted,inserted+1) after both reference calls,
    // then to [data,inserted+1) after the prefix copy has completed.
    try {
        auto* source=static_cast<const Binding*>(value);
        // IRefCountClass slots 0 (retain) / 1 (release), implementations
        // 0x1401f92b0 / 0x1401f92c0: uint32(void*).
        inserted->Texture=source->Texture; Add_Reference(inserted->Texture); inserted->Value=source->Value;
        inserted->Shader=source->Shader; Add_Reference(inserted->Shader); cleanupFirst=inserted;
        if(pos==v->Last) Copy_Texture_Records_RA(self,v->First,v->Last,data);
        else { Copy_Texture_Shader_Bindings_OZ(self,v->First,pos,data); cleanupFirst=data; Copy_Texture_Shader_Bindings_OZ(self,pos,v->Last,inserted+1); }
    } catch(...) { Destroy_Texture_Records_RD(self,cleanupFirst,cleanupLast); statics::Deallocate<0x18>(self,reinterpret_cast<std::uint8_t*>(data),capacity); throw; }
    // Old bindings release their shader first, then their texture (slot 1).
    if(v->First) { Destroy_Bindings(v->First,v->Last); game_stl::Deallocate_Bytes(v->First,v->capacity()*24); }
    v->First=data; v->Last=data+size+1; v->End=data+capacity; return inserted;
}
REIMPL_REPLACE(0x14014e890,leaf::Insert_Binding_SX);

void Emit_Selected_Geometry_SX(void* self,std::uintptr_t unused,std::uint32_t material,std::uint32_t layerMaterial,std::uint32_t state) {
    auto* selector=static_cast<RenderSelector*>(self); std::uint32_t triple[3]={material,layerMaterial,state};
    if(selector->Mode==0) {
        const auto quality=engine::graphics::Shadow_Batches_Require_Quality()?static_cast<std::int32_t>(engine::graphics::Shader_Quality()):1;
        engine::graphics::Fill_Terrain_Shadow_Batches(static_cast<std::int32_t>(material),static_cast<std::int32_t>(state),quality);
    } else if(selector->Mode==1) {
        const auto quality=static_cast<const engine::graphics::Terrain_Decal_Task*>(self)->Quality;
        engine::graphics::Fill_Terrain_Decal_Buckets(selector->Owner,static_cast<int>(layerMaterial),static_cast<int>(state),quality);
    } else if(selector->Mode==2) {
        engine::graphics::Fill_Terrain_Ribbon_Task(self,reinterpret_cast<void*>(unused),static_cast<int>(material),static_cast<int>(layerMaterial),static_cast<int>(state));
    } else if(selector->Mode==3 || selector->Mode==5) {
        engine::graphics::Fill_Terrain_Spline_Task(self,reinterpret_cast<void*>(unused),static_cast<int>(material),static_cast<int>(layerMaterial),static_cast<int>(state));
    }
}
REIMPL_REPLACE(0x140194ef0,leaf::Emit_Selected_Geometry_SX);
void Emit_Active_Splines_SX(void* self,std::uintptr_t unused,const std::uint32_t* triple) {
    auto* owner=static_cast<ListOwner*>(self); const auto count=owner->Lists->Splines.Count;
    for(std::uint32_t i=0;i<count;++i) { auto* object=List_Element(owner->Lists->Splines,i); if(static_cast<const engine::graphics::Terrain_Spline*>(object)->Height_Mode) Fill_Spline_Draw_Buffers_SO(object,unused,triple); }
}
REIMPL_REPLACE(0x140192390,leaf::Emit_Active_Splines_SX);
void Interpolate_Orbital_Position_SX(void* self,const void* start,const void* finish,std::int32_t frame,float position,float* output,bool useA) {
    float origin[4],a[4],b[4]; Sample_Anchor_Position_SQ(self,origin,frame); Resolve_Object_Location_SK(self,start,a,useA); Resolve_Object_Location_SK(self,finish,b,useA);
    if(a[0]==b[0] && a[1]==b[1] && a[2]==b[2]) { output[0]=a[0]; output[1]=a[1]; output[2]=a[2]; return; }
    float ax=a[0]-origin[0],ay=a[1]-origin[1],az=a[2]-origin[2];
    float bx=b[0]-origin[0],by=b[1]-origin[1],bz=b[2]-origin[2];
    float za=0.0f,zb=0.0f;
    const float ra=foundation::Square_Root((ax*ax+ay*ay)+0.0f);
    if(ra>0.0f) { const float scale=1.0f/ra; ax=ax*scale; ay=ay*scale; za=scale*0.0f; }
    const float rb=foundation::Square_Root((bx*bx+by*by)+0.0f);
    if(rb>0.0f) { const float scale=1.0f/rb; bx=bx*scale; by=scale*by; zb=scale*0.0f; }
    const float radians=reimpl::original<float(*)(float)>(0x1407823c8)((ax*bx+ay*by)+za*zb);
    // Constants at 0x1408007dc/0x1408007d4/0x1408007f4 are loaded and
    // multiplied/divided in this order; keep the rounding before conversion.
    const float turn=(360.0f);
    const float pi2=(0x1.921fb6p+1f) * (2.0f);
    float angle=radians*(turn/pi2);
    const auto* first=static_cast<const KeyFrame*>(start); const auto* last=static_cast<const KeyFrame*>(finish);
    const float fraction=Integrated_Ramp_CA(reinterpret_cast<std::uintptr_t>(self),position,first->Rise,last->Fall);
    if((ax*by+bx*(-ay))+zb*0.0f<0.0f) angle=turn-angle;
    if(first->Reverse) angle=turn-(turn-angle)*fraction; else angle=angle*fraction;
    const float radius=ra+(rb-ra)*fraction; ax=ax*radius; ay=ay*radius; az=(bz-az)*fraction+az;
    float matrix[12]={1,0,0,0,0,1,0,0,0,0,1,0};
    Rotate_Matrix_Z_BP(matrix,(pi2/turn)*angle);
    output[0]=origin[0]+(((matrix[0]*ax+matrix[1]*ay)+matrix[2]*az)+matrix[3]);
    output[2]=origin[2]+(((matrix[8]*ax+matrix[9]*ay)+matrix[10]*az)+matrix[11]);
    output[1]=origin[1]+(((matrix[4]*ax+matrix[5]*ay)+matrix[6]*az)+matrix[7]);
}
REIMPL_REPLACE(0x14049a610,leaf::Interpolate_Orbital_Position_SX);
void Append_Line_Segment_SX(void* self,float distance,float time,const float* size,const float* color) {
    auto* owner=static_cast<LineOwner*>(self); LineRecord line;
    line.Size[0]=0; line.Size[1]=0;
    ::Float4_Set_One(line.Color);
    std::memcpy(line.Color,color,16); std::memcpy(line.Size,size,8);
    auto channel=[](float f) { return static_cast<std::uint32_t>(_mm_cvttss_si32(_mm_set_ss(f*255.0f))); };
    line.Packed=((((channel(color[3])<<8)|(channel(color[0])&255))<<8)|(channel(color[1])&255))<<8|(channel(color[2])&255);
    line.Sign=distance>=0.0f?1:-1; line.Distance=std::fabs(distance); line.Time=time;
    line.Frame=line.Sign>0?0:_mm_cvttss_si32(_mm_set_ss(time));
    const float x=owner->Start[0]-owner->Finish[0],y=owner->Start[1]-owner->Finish[1],z=owner->Start[2]-owner->Finish[2];
    const float along=foundation::Square_Root((x*x+y*y)+z*z)*distance;
    line.Vertices[0][0]=-size[1]*0.5f; line.Vertices[0][1]=0; line.Vertices[0][2]=along-size[0]*0.5f;
    line.Vertices[1][0]=-size[1]*0.5f; line.Vertices[1][1]=0; line.Vertices[1][2]=size[0]*0.5f+along;
    line.Vertices[2][0]=size[1]*0.5f; line.Vertices[2][1]=0; line.Vertices[2][2]=size[0]*0.5f+along;
    line.Vertices[3][0]=size[1]*0.5f; line.Vertices[3][1]=0; line.Vertices[3][2]=size[0]*0.5f+along;
    line.Vertices[4][0]=size[1]*0.5f; line.Vertices[4][1]=0; line.Vertices[4][2]=along-size[0]*0.5f;
    line.Vertices[5][0]=-size[1]*0.5f; line.Vertices[5][1]=0; line.Vertices[5][2]=along-size[0]*0.5f;
    if(owner->Lines.Last==owner->Lines.End) Insert_Record116_SJ(&owner->Lines,owner->Lines.Last,&line);
    else { leaf::Copy_Line_Segment116_JR(owner->Lines.Last,&line); ++owner->Lines.Last; }

}
REIMPL_REPLACE(0x14037e650,leaf::Append_Line_Segment_SX);
std::uintptr_t Append_Name_Pair_SX(void* self,const void* value) {
    auto* v=static_cast<game_stl::Vector<NamePair>*>(self); auto* source=static_cast<const NamePair*>(value); auto* dest=v->Last;
    if(dest==v->End) return reinterpret_cast<std::uintptr_t>(Insert_Name_Pair_SJ(self,dest,value));
    Copy_String_Construct(&dest->Name,&source->Name);
    try { Copy_String_Construct(&dest->Text,&source->Text); } catch(...) { game_stl::Tidy(&dest->Name);throw; }
    dest->Value=source->Value; v->Last+=1; return source->Value;
}
REIMPL_REPLACE(0x14051f970,leaf::Append_Name_Pair_SX);

} // namespace leaf
namespace {
#define FIELD(T,F,O) static_assert(offsetof(T,F)==O)
// Tree node links/color/nil plus the uint32 CRC key and mapped value.
struct CrcNode { CrcNode* Left; CrcNode* Parent; CrcNode* Right; std::uint8_t Color,Nil; std::uint8_t Pad1a[2]; std::uint32_t Key,Value; };
FIELD(CrcNode,Left,0); FIELD(CrcNode,Parent,8); FIELD(CrcNode,Right,16); FIELD(CrcNode,Color,24); FIELD(CrcNode,Nil,25); FIELD(CrcNode,Key,28); FIELD(CrcNode,Value,32); static_assert(sizeof(CrcNode)==0x28);
struct CrcMap { CrcNode* Head; std::uint64_t Size; }; FIELD(CrcMap,Head,0); FIELD(CrcMap,Size,8);
struct InsertLocation { CrcNode* Parent; std::uint32_t Left; std::uint32_t Pad; }; FIELD(InsertLocation,Parent,0); FIELD(InsertLocation,Left,8);
struct StoryEntry { const char* Name; std::uint32_t Type; std::uint32_t Pad; }; FIELD(StoryEntry,Name,0); FIELD(StoryEntry,Type,8); static_assert(sizeof(StoryEntry)==16);
struct SelectionObject { std::uint8_t Pad[0x208]; std::int32_t Type; }; FIELD(SelectionObject,Type,0x208);
struct SelectionNode { SelectionNode* Left; SelectionNode* Parent; SelectionNode* Right; std::uint8_t Color,Nil; std::uint8_t Pad1a[0xe]; void* Object; };
FIELD(SelectionNode,Left,0); FIELD(SelectionNode,Parent,8); FIELD(SelectionNode,Right,16); FIELD(SelectionNode,Nil,25); FIELD(SelectionNode,Object,0x28);
struct SelectionOwner { void* Unused; SelectionNode* Head; }; FIELD(SelectionOwner,Head,8);
struct PrimitiveRange { void* Buffer; std::uint32_t Unknown; std::int32_t Base; std::uint32_t Count,Stride,Fvf; }; FIELD(PrimitiveRange,Buffer,0); FIELD(PrimitiveRange,Base,0xc); FIELD(PrimitiveRange,Count,0x10); FIELD(PrimitiveRange,Stride,0x14); FIELD(PrimitiveRange,Fvf,0x18);
struct IndexMesh { std::uint32_t PrimitiveCount; std::int32_t VertexCount; std::uint8_t Pad08[0x10]; void* Indices; }; FIELD(IndexMesh,PrimitiveCount,0); FIELD(IndexMesh,VertexCount,4); FIELD(IndexMesh,Indices,0x18);
struct DefaultMesh { std::uint8_t Pad[0x38]; void* Indices; }; FIELD(DefaultMesh,Indices,0x38);
struct DrawMesh { std::uint8_t Pad[8]; DefaultMesh* Default; std::uint8_t Pad10[4]; std::uint32_t Stride,Fvf; std::uint8_t Pad1c[4]; void* Buffer; std::uint8_t Pad28[0x18]; IndexMesh* Mesh; };
FIELD(DrawMesh,Default,8); FIELD(DrawMesh,Stride,0x14); FIELD(DrawMesh,Fvf,0x18); FIELD(DrawMesh,Buffer,0x20); FIELD(DrawMesh,Mesh,0x40);
struct DrawStats { float Vertices,Draws; std::uint8_t Pad[0x28]; }; FIELD(DrawStats,Vertices,0); FIELD(DrawStats,Draws,4); static_assert(sizeof(DrawStats)==0x30);
struct AnimationRequest { void* Object; std::uint32_t A,B,C,D; float E,F; std::uint8_t Flag; std::uint8_t Pad21[3]; float G,H,I; };
FIELD(AnimationRequest,Object,0); FIELD(AnimationRequest,A,8); FIELD(AnimationRequest,B,0xc); FIELD(AnimationRequest,C,0x10); FIELD(AnimationRequest,D,0x14); FIELD(AnimationRequest,E,0x18); FIELD(AnimationRequest,F,0x1c); FIELD(AnimationRequest,Flag,0x20); FIELD(AnimationRequest,G,0x24); FIELD(AnimationRequest,H,0x28); FIELD(AnimationRequest,I,0x2c); static_assert(sizeof(AnimationRequest)==0x30);
struct AnimationOwner { std::uint8_t Pad[0x2a0]; void* Source; }; FIELD(AnimationOwner,Source,0x2a0);
struct Packet { std::uint8_t Pad[0x80]; std::int32_t Channel; }; FIELD(Packet,Channel,0x80);
struct PacketNode { void* Next; void* Previous; Packet* Value; }; FIELD(PacketNode,Value,0x10);
struct PacketQueue { std::uint8_t Pad[0x20]; PacketNode** First; std::uint64_t Count; std::uint8_t Pad30[0x3c]; std::int32_t Channel; std::uint8_t Pad70[0x20]; CRITICAL_SECTION Lock; };
FIELD(PacketQueue,First,0x20); FIELD(PacketQueue,Count,0x28); FIELD(PacketQueue,Channel,0x6c); FIELD(PacketQueue,Lock,0x90);
struct FrameSample { std::uint32_t Unknown,A,B; }; FIELD(FrameSample,A,4); FIELD(FrameSample,B,8); static_assert(sizeof(FrameSample)==12);
struct FrameEvent { std::uint32_t Frame; std::uint8_t Pad04[8]; std::int32_t Period; std::uint8_t Pad10[4]; std::uint8_t Disabled; std::uint8_t Pad15[0x1f]; std::uint8_t Limited; std::uint8_t Pad35[0x1f]; FrameSample Samples[256]; };
FIELD(FrameEvent,Frame,0); FIELD(FrameEvent,Period,0xc); FIELD(FrameEvent,Disabled,0x14); FIELD(FrameEvent,Limited,0x34); FIELD(FrameEvent,Samples,0x54);
struct Combo { std::uint8_t Pad[0x78]; std::uint8_t Enabled; std::uint8_t Pad79[0x6f]; std::uint8_t Blocked; std::uint8_t Pade9[0x127]; std::uint8_t Texture[0xb0]; std::uint32_t Left,Top,Width,Height; std::uint8_t Pad2d0[0xc8]; std::uint8_t Open; std::uint8_t Pad399[3]; float X,Y,W,H; };
FIELD(Combo,Enabled,0x78); FIELD(Combo,Blocked,0xe8); FIELD(Combo,Texture,0x210); FIELD(Combo,Left,0x2c0); FIELD(Combo,Top,0x2c4); FIELD(Combo,Width,0x2c8); FIELD(Combo,Height,0x2cc); FIELD(Combo,Open,0x398); FIELD(Combo,X,0x39c); FIELD(Combo,Y,0x3a0); FIELD(Combo,W,0x3a4); FIELD(Combo,H,0x3a8);
struct Mouse { std::uint32_t Unknown; float X,Y; }; FIELD(Mouse,X,4); FIELD(Mouse,Y,8);
#undef FIELD
}
namespace leaf {
void Populate_Story_Type_Map_SX() {
    engine::story::Populate_Name_Registry();
}

REIMPL_REPLACE(0x140451cd0,leaf::Populate_Story_Type_Map_SX);
void* Find_Selection_Type_SX(void* self,std::int32_t type,std::int32_t ownerIndex) {
    const auto& factions = engine::factions::Primary().Objects;
    if (ownerIndex < 0 || ownerIndex >= factions.Count() || !factions[ownerIndex]) return nullptr;
    void* expected = factions[ownerIndex];
    auto* owner=static_cast<SelectionOwner*>(self); auto* node=owner->Head->Left;
    while(node!=owner->Head) {
        auto* object=node->Object;
        if (object && static_cast<SelectionObject*>(object)->Type == type && Find_Owner_Named_Element_RV(object) == expected) return object;
        if(!node->Right->Nil) { node=node->Right; while(!node->Left->Nil) node=node->Left; }
        else { auto* parent=node->Parent; while(!parent->Nil && node==parent->Right) { node=parent; parent=parent->Parent; } node=parent; }
    }
    return nullptr;
}
REIMPL_REPLACE(0x140479320,leaf::Find_Selection_Type_SX);
void Clear_Contained_GUI_Indices_SX(void*,void* object) {
    if (!object) return;
    foundation::OwnedTrivialVector<GameObjectClass*> members;
    Append_Contained_Objects_CF(object,members.Storage(),0);
    for (int i=0; i<members.Count(); ++i) {
        auto* unit = members[i];
        if (!unit) continue;
        const auto slot = unit->GUIData ? unit->GUIData->Field_08 : -1;
        if (slot == *engine::config::Game_Constants_Field<std::int32_t,0x120b0>())
            Dispatch_GUI_Index_AD(unit,-1);
    }
}
REIMPL_REPLACE(0x1403ccdd0,leaf::Clear_Contained_GUI_Indices_SX);
bool Draw_Buffer_Range_SX(void* self,std::int32_t primitive,void* indices,std::uint8_t consume) {
    auto* range=static_cast<PrimitiveRange*>(self); std::uint32_t start,count;
    Bind_And_Read_Vertex_Range(indices,&start,&count,consume); Set_Global_FVF_RX(range->Fvf); Set_Stream_Source_MS(0,range->Buffer,0,0x24);
    std::int32_t signedCount=static_cast<std::int32_t>(count);
    switch(primitive) { case 0:signedCount/=3;break;case 1:case 2:signedCount=static_cast<std::int32_t>(count-2);break;case 3:signedCount/=2;break;case 4:signedCount/=4;break;default:break; }
    Draw_Indexed_Primitive_NA(engine::graphics::Primitive_Types[primitive],range->Base,0,range->Count,start,static_cast<std::uint32_t>(signedCount));
    if(consume) { range->Base=static_cast<std::int32_t>(static_cast<std::uint32_t>(range->Base)+range->Count); range->Count=0; } return true;
}
REIMPL_REPLACE(0x140185a80,leaf::Draw_Buffer_Range_SX);
void Draw_Index_Mesh_SX(void* self) {
    engine::graphics::Draw_Terrain_Overlay_Patch(self);
}
REIMPL_REPLACE(0x1401b6110,leaf::Draw_Index_Mesh_SX);
std::uintptr_t Copy_Animation_Request_SX(void* self,void* output) {
    auto* owner=static_cast<AnimationOwner*>(self); if(owner->Source) return reinterpret_cast<std::uintptr_t>(Copy_Referenced_Member_SF(owner->Source,output));
    AnimationRequest local; Init_Record30_Default(&local); auto* out=static_cast<AnimationRequest*>(output);
    if(out->Object!=local.Object) {
        if(out->Object) {
            // signature from call site 0x1403955d1: RCX and RDX both
            // hold the old reference; the result is unused.
            Slot<void(*)(void*,void*)>(out->Object,1)(out->Object,out->Object);
        }
        out->Object=local.Object;
        // signature from call site 0x1403955e4: RCX new object, slot 0 retain.
        if(local.Object) Slot<void(*)(void*)>(local.Object,0)(local.Object);
    }
    out->A=local.A; out->B=local.B; out->E=local.E; out->C=local.C; out->D=local.D; out->F=local.F; out->G=local.G; out->Flag=local.Flag; out->H=local.H; out->I=local.I;
    return Reset_Animation_Request_OS(&local);
}
REIMPL_REPLACE(0x140395590,leaf::Copy_Animation_Request_SX);
std::uintptr_t Post_Frame_Event_SX(void* self,std::uint8_t force) {
    auto* state=static_cast<FrameEvent*>(self); std::uintptr_t result=state->Limited;
    if(state->Limited && state->Period<=0) return result;
    if(state->Disabled) return result;
    if(state->Limited && state->Period<=0) return result;
    if(!force) { const auto divisor=static_cast<std::uint32_t>(state->Period); result=state->Frame/divisor; if(state->Frame%divisor) return result; }
    auto* memory=game_stl::Game_New(0x38); if(!memory) return 0;
    auto* event=new(memory)FrameInfoEventClass(); if(!event) return 0;
    const auto frame=state->Frame; const auto& sample=state->Samples[frame&255]; Set_Triple_RZ(event,frame,sample.B,sample.A);
    return Add_Outgoing_Event_SL(events::Outgoing_Field<void>(),event)?1:0;
}
REIMPL_REPLACE(0x14027d6a0,leaf::Post_Frame_Event_SX);
void Update_Combo_Hover_SX(void* self,const void* mouse) {
    // GUIGadgetComboboxClass vtable 0x1408504d0 slot 15, input event handler.
    auto* combo=static_cast<Combo*>(self); auto* point=static_cast<const Mouse*>(mouse); Save_Current_Dword_SD(self);
    if(!combo->Enabled || !combo->Open || combo->Blocked) return;
    if(!(point->X>=combo->X) || !(point->Y>=combo->Y)) return;
    // The two upper-bound branches are JA: unordered does not exit here.
    if(point->X>combo->X+combo->W || point->Y>combo->Y+combo->H) return;
    Set_Texture_Pixel_Rect_BQ(combo->Texture,combo->Left,combo->Top,combo->Width,combo->Height);
}
REIMPL_REPLACE(0x1401e99e0,leaf::Update_Combo_Hover_SX);
void Parse_Tactical_Camera_Entries_SX(void* context,void* cursor) {engine::camera::Parse_Tactical_Properties(context,cursor);}
REIMPL_REPLACE(0x14047fe60,leaf::Parse_Tactical_Camera_Entries_SX);
void Set_Widescreen_Aspect_SX(std::uint8_t wide,float ratio) {
    *player_profile::Field<std::uint8_t>(&PlayerProfileClass::WidescreenMonitor)=wide; float value=wide?1.7777778f:1.3333334f;
    // UCOMISS / JE treats NaN exactly like zero for the override test.
    const bool overrideRatio=ratio!=0.0f && !std::isnan(ratio); if(overrideRatio) value=ratio;
    if(wide && overrideRatio && value>(0x1.666666p+0f)) *player_profile::Field<float>(&PlayerProfileClass::WidescreenAspectRatio)=value;
    Set_Global_Scale_RZ(value); (&player_profile::Global())->PlayerProfileClass::Save();
}
REIMPL_REPLACE(0x14025e390,leaf::Set_Widescreen_Aspect_SX);
} // namespace leaf
