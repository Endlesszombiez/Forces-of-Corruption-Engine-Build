#include "game/render/particle_owner_dispatch.hpp"
#include "game/simulation/work_profile.hpp"
#include "game/render/particle_state.hpp"
#include "game/foundation/path.hpp"
#include "game/render/light_source.hpp"
#include "game/render/hierarchy_model.hpp"
#include "game/foundation/memory.hpp"
#include <memory>
#include <string>
#include "game/anim/clip_loading.hpp"
#include "game/anim/skeleton.hpp"
#include "game/leaf/leaf_ws/leaf_api_ws.hpp"
#include "game/render/asset_loading.hpp"
#include "game/render/renderable_mesh_type.hpp"
#include "game/render/transform_state.hpp"
#include "game/render/particles.hpp"
#include "game/render/particle_geometry.hpp"
#include "game/render/particle_constants.hpp"
#include "game/render/particle_curves.hpp"
#include "game/render/asset_manager_state.hpp"
#include "game/render/render_thread.hpp"
#include "game/leaf/leaf_rw/leaf_api_rw.hpp"
#include "game/render/callback_queue.hpp"
#include "game/render/device_state.hpp"
#include "game/threading/thread_identity.hpp"
#include "leaf_api_yi.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/io/file_class.hpp"
#include "game/ramfile/ram_file_class.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/anim/animation_clip.hpp"
#include "game/core/debug.hpp"
#include "game/leaf/leaf_bn/leaf_api_bn.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_by/leaf_api_by.hpp"
#include "game/leaf/leaf_cn/leaf_api_cn.hpp"
#include "game/leaf/leaf_im/leaf_api_im.hpp"
#include "game/leaf/leaf_jj/leaf_api_jj.hpp"
#include "game/leaf/leaf_kb/leaf_api_kb.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_li/leaf_api_li.hpp"
#include "game/leaf/leaf_lk/leaf_api_lk.hpp"
#include "game/leaf/leaf_m/leaf_api_m.hpp"
#include "game/leaf/leaf_nt/leaf_api_nt.hpp"
#include "game/leaf/leaf_oj/leaf_api_oj.hpp"
#include "game/leaf/leaf_oq/leaf_api_oq.hpp"
#include "game/leaf/leaf_ou/leaf_api_ou.hpp"
#include "game/leaf/leaf_ow/leaf_api_ow.hpp"
#include "game/leaf/leaf_pa/leaf_api_pa.hpp"
#include "game/leaf/leaf_pb/leaf_api_pb.hpp"
#include "game/leaf/leaf_pf/leaf_api_pf.hpp"
#include "game/leaf/leaf_pg/leaf_api_pg.hpp"
#include "game/leaf/leaf_ph/leaf_api_ph.hpp"
#include "game/leaf/leaf_pu/leaf_api_pu.hpp"
#include "game/leaf/leaf_qb/leaf_api_qb.hpp"
#include "game/leaf/leaf_qi/leaf_api_qi.hpp"
#include "game/leaf/leaf_se/leaf_api_se.hpp"
#include "game/leaf/leaf_rx/leaf_api_rx.hpp"
#include "game/leaf/leaf_st/leaf_api_st.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_td/leaf_api_td.hpp"
#include "game/leaf/leaf_tl/leaf_api_tl.hpp"
#include "game/leaf/leaf_tw/leaf_api_tw.hpp"
#include "game/leaf/leaf_tx/leaf_api_tx.hpp"
#include "game/leaf/leaf_vp/leaf_api_vp.hpp"
#include "game/leaf/leaf_vs/leaf_api_vs.hpp"
#include "game/leaf/leaf_wk/leaf_api_wk.hpp"
#include "game/leaf/leaf_wp/leaf_api_wp.hpp"
#include "game/leaf/leaf_xo/leaf_api_xo.hpp"
#include "game/leaf/leaf_yg/leaf_api_yg.hpp"

#include <windows.h>
#include <d3d9.h>
#include <xmmintrin.h>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>
#include <new>

namespace {
using U8=std::uint8_t;
using U32=std::uint32_t;
using I32=std::int32_t;
using U64=std::uint64_t;
using UP=std::uintptr_t;
using String=game_stl::String;
template<class T> using Vector=game_stl::Vector<T>;

// Three-component position copied by 140161e60 / 140168130.
struct Point {
    float X;
    float Y;
    float Z;
};
static_assert(offsetof(Point, X) == 0x0);
static_assert(offsetof(Point, Y) == 0x4);
static_assert(offsetof(Point, Z) == 0x8);

// Min/max box written by 1401a58f0.
struct Box {
    U32 Tag;
    Point Minimum;
    Point Maximum;
};
static_assert(offsetof(Box, Tag) == 0x0);
static_assert(offsetof(Box, Minimum) == 0x4);
static_assert(offsetof(Box, Maximum) == 0x10);

// alParticleConstants fields evidenced by 140168130, 140163da0, 140161e60; constructor 14019d200.
struct Constants {
    void* VTable;
    U8 Pad_8[0x408];
    I32 Id;
    U8 Pad_414[0x50];
    I32 State;
    U8 Pad_468[0x18];
    float HalfLifetime;
    U8 Pad_484[0x28];
    Box SpawnBounds;
    U8 Pad_4c8[0x398];
    float Variation;
    U8 Pad_864[0x8];
    I32 Mode;
    I32 RenderMode;
    U8 Pad_874[0x4];
    float Duration;
    U8 Pad_87c[0x3];
    U8 Burst;
    float Lifetime;
    U8 Pad_884[0x14];
    U32 Counter;
    U8 Pad_89c[0x4];
    U8 RateMode;
    U8 Pad_8a1[0xf];
    I32 EmissionMode;
    U8 Pad_8b4[0x4];
    float Interval;
    I32 RateCount;
    I32 Count;
    I32 Pending;
    void* Texture;
    char TextureName[0x400];
    void* OtherTexture;
    char OtherTextureName[0x400];
    U8 Pad_10d8[0x4];
    U8 Flag10dc;
    U8 Pad_10dd[0xb];
    Point Offset;
    U8 Pad_10f4[0x4];
    U32 Counter10f8;
    U8 Pad_10fc[0x4];
    U32 Counter1100;
    U8 Pad_1104[0x3];
    U8 Linked;
    Constants* FirstLink;
    Constants* SecondLink;
};
static_assert(offsetof(Constants, VTable) == 0x0);
static_assert(offsetof(Constants, Id) == 0x410);
static_assert(offsetof(Constants, State) == 0x464);
static_assert(offsetof(Constants, HalfLifetime) == 0x480);
static_assert(offsetof(Constants, SpawnBounds) == 0x4ac);
static_assert(offsetof(Constants, Variation) == 0x860);
static_assert(offsetof(Constants, Mode) == 0x86c);
static_assert(offsetof(Constants, RenderMode) == 0x870);
static_assert(offsetof(Constants, Duration) == 0x878);
static_assert(offsetof(Constants, Burst) == 0x87f);
static_assert(offsetof(Constants, Lifetime) == 0x880);
static_assert(offsetof(Constants, Counter) == 0x898);
static_assert(offsetof(Constants, RateMode) == 0x8a0);
static_assert(offsetof(Constants, EmissionMode) == 0x8b0);
static_assert(offsetof(Constants, Interval) == 0x8b8);
static_assert(offsetof(Constants, RateCount) == 0x8bc);
static_assert(offsetof(Constants, Count) == 0x8c0);
static_assert(offsetof(Constants, Pending) == 0x8c4);
static_assert(offsetof(Constants, Texture) == 0x8c8);
static_assert(offsetof(Constants, TextureName) == 0x8d0);
static_assert(offsetof(Constants, OtherTexture) == 0xcd0);
static_assert(offsetof(Constants, OtherTextureName) == 0xcd8);
static_assert(offsetof(Constants, Flag10dc) == 0x10dc);
static_assert(offsetof(Constants, Offset) == 0x10e8);
static_assert(offsetof(Constants, Counter10f8) == 0x10f8);
static_assert(offsetof(Constants, Counter1100) == 0x1100);
static_assert(offsetof(Constants, Linked) == 0x1107);
static_assert(offsetof(Constants, FirstLink) == 0x1108);
static_assert(offsetof(Constants, SecondLink) == 0x1110);

// 0x70-byte particle array element; activity byte 140161ec7.
struct Particle {
    Point Position;
    U8 Pad_c[0x62];
    U8 Active;
    U8 Tail;
};
static_assert(offsetof(Particle, Position) == 0x0);
static_assert(offsetof(Particle, Active) == 0x6e);
static_assert(offsetof(Particle, Tail) == 0x6f);
static_assert(sizeof(Particle)==0x70);

// alParticles (RTTI 1408199c0); fields used by this group.
struct Particles {
    void* VTable;
    U8 Pad_8[0x8];
    void* Interface10;
    U8 Pad_18[0x8];
    void* Interface20;
    U8 Pad_28[0xa0];
    Particle* Records;
    Vector<std::uint16_t> Indices;
    U64 ZeroE8;
    const void* ModeTable;
    I32 CountF8;
    U8 Pad_fc[0x4];
    void* Group;
    U8 Flag108;
    U8 Pad_109[0x3];
    U32 Value10c;
    U8 Pad_110[0x8];
    Constants* Definition;
    float Value120;
    U32 Value124;
    U8 Pad_128[0x60];
    Point Value188;
    U8 Pending;
    U8 Pad_195[0x3];
    Point Previous;
    Point Position;
    float Scale;
    U8 Pad_1b4[0x4];
    U32 Counter1b8;
    U8 Flag1bc;
    U8 Flag1bd;
    U8 Pad_1be[0x2];
    float Value1c0;
    U8 Pad_1c4[0x30];
    I32 Count;
    Vector<void*> Vector1f8;
    U8 Pad_210[0x20];
    Particles* LinkedParticles;
    U64 Zero238;
    U64 Zero240;
    U64 Zero248;
    U64 Zero250;
    U64 LinkIds;
    U64 Zero260;
    U8 Reset;
    U8 Pad_269[0x7];
    Vector<void*> Vector270;
    U64 Zero288;
    U8 Flag290;
    U8 Pad_291[0x7];
    U64 Zero298;
    float Amount;
    U8 Pad_2a4[0x4];
    Vector<void*> Vector2a8;
    U8 Pad_2c0[0x4];
    U32 Zero2c4;
    U32 Mode;
    U8 Flag2cc;
};
static_assert(offsetof(Particles, VTable) == 0x0);
static_assert(offsetof(Particles, Interface10) == 0x10);
static_assert(offsetof(Particles, Interface20) == 0x20);
static_assert(offsetof(Particles, Records) == 0xc8);
static_assert(offsetof(Particles, Indices) == 0xd0);
static_assert(offsetof(Particles, ZeroE8) == 0xe8);
static_assert(offsetof(Particles, ModeTable) == 0xf0);
static_assert(offsetof(Particles, CountF8) == 0xf8);
static_assert(offsetof(Particles, Group) == 0x100);
static_assert(offsetof(Particles, Flag108) == 0x108);
static_assert(offsetof(Particles, Value10c) == 0x10c);
static_assert(offsetof(Particles, Definition) == 0x118);
static_assert(offsetof(Particles, Value120) == 0x120);
static_assert(offsetof(Particles, Value124) == 0x124);
static_assert(offsetof(Particles, Value188) == 0x188);
static_assert(offsetof(Particles, Pending) == 0x194);
static_assert(offsetof(Particles, Previous) == 0x198);
static_assert(offsetof(Particles, Position) == 0x1a4);
static_assert(offsetof(Particles, Scale) == 0x1b0);
static_assert(offsetof(Particles, Counter1b8) == 0x1b8);
static_assert(offsetof(Particles, Flag1bc) == 0x1bc);
static_assert(offsetof(Particles, Flag1bd) == 0x1bd);
static_assert(offsetof(Particles, Value1c0) == 0x1c0);
static_assert(offsetof(Particles, Count) == 0x1f4);
static_assert(offsetof(Particles, Vector1f8) == 0x1f8);
static_assert(offsetof(Particles, LinkedParticles) == 0x230);
static_assert(offsetof(Particles, Zero238) == 0x238);
static_assert(offsetof(Particles, Zero240) == 0x240);
static_assert(offsetof(Particles, Zero248) == 0x248);
static_assert(offsetof(Particles, Zero250) == 0x250);
static_assert(offsetof(Particles, LinkIds) == 0x258);
static_assert(offsetof(Particles, Zero260) == 0x260);
static_assert(offsetof(Particles, Reset) == 0x268);
static_assert(offsetof(Particles, Vector270) == 0x270);
static_assert(offsetof(Particles, Zero288) == 0x288);
static_assert(offsetof(Particles, Flag290) == 0x290);
static_assert(offsetof(Particles, Zero298) == 0x298);
static_assert(offsetof(Particles, Amount) == 0x2a0);
static_assert(offsetof(Particles, Vector2a8) == 0x2a8);
static_assert(offsetof(Particles, Zero2c4) == 0x2c4);
static_assert(offsetof(Particles, Mode) == 0x2c8);
static_assert(offsetof(Particles, Flag2cc) == 0x2cc);

// alParticleGroup list / model / state bytes in 140171eb0, 140163da0.
struct ParticleGroup {
    U8 Pad_0[0xd0];
    Vector<void*> ParticlesList;
    U8 Pad_e8[0x108];
    void* Model;
    U8 Pad_1f8[0xac];
    U8 Flag2a4;
    U8 Flag2a5;
};
static_assert(offsetof(ParticleGroup, ParticlesList) == 0xd0);
static_assert(offsetof(ParticleGroup, Model) == 0x1f0);
static_assert(offsetof(ParticleGroup, Flag2a4) == 0x2a4);
static_assert(offsetof(ParticleGroup, Flag2a5) == 0x2a5);

// alEmitter (RTTI 140819248); name buffers bounded by adjacent fields.
struct Emitter {
    void* VTable;
    U8 Pad_8[0x8];
    void* Interface10;
    U8 Pad_18[0x8];
    void* Interface20;
    U8 Pad_28[0xa0];
    void* Current;
    void* Group;
    char Name[0xfe];
    char Source[0x106];
    U32 Value2dc;
    U8 Pad_2e0[0xc];
    U8 Enabled;
    U8 Flag2ed;
    U8 Pad_2ee[0x2];
    U32 Zero2f0;
};
static_assert(offsetof(Emitter, VTable) == 0x0);
static_assert(offsetof(Emitter, Interface10) == 0x10);
static_assert(offsetof(Emitter, Interface20) == 0x20);
static_assert(offsetof(Emitter, Current) == 0xc8);
static_assert(offsetof(Emitter, Group) == 0xd0);
static_assert(offsetof(Emitter, Name) == 0xd8);
static_assert(offsetof(Emitter, Source) == 0x1d6);
static_assert(offsetof(Emitter, Value2dc) == 0x2dc);
static_assert(offsetof(Emitter, Enabled) == 0x2ec);
static_assert(offsetof(Emitter, Flag2ed) == 0x2ed);
static_assert(offsetof(Emitter, Zero2f0) == 0x2f0);

// Type-chain links returned by renderable slot 4 in 14012baf8.
struct TypeInfo {
    U8 Pad_0[0x8];
    TypeInfo* Base;
};
static_assert(offsetof(TypeInfo, Base) == 0x8);

// alRenderable fields touched by the hierarchical model loader.
struct Renderable {
    U8 Pad_0[0x30];
    U8 Flags30;
    U8 Flags31;
    U8 Pad_32[0x7e];
    void* Owner;
    U8 Pad_b8[0xc];
    I32 Alternate;
};
static_assert(offsetof(Renderable, Flags30) == 0x30);
static_assert(offsetof(Renderable, Flags31) == 0x31);
static_assert(offsetof(Renderable, Owner) == 0xb0);
static_assert(offsetof(Renderable, Alternate) == 0xc4);

// 16-byte indexed reference; padding is deliberately not initialized.
struct Child {
    I32 Index;
    U8 Pad_4[0x4];
    void* Object;
};
static_assert(offsetof(Child, Index) == 0x0);
static_assert(offsetof(Child, Object) == 0x8);
static_assert(sizeof(Child)==0x10);

// alHModel loader fields; constructor 14012b080.
struct HModel {
    U8 Pad_0[0xc4];
    I32 Alternate;
    String Name;
    void* Skeleton;
    Vector<Child> Children;
    U8 Pad_108[0xa0];
    I32 State;
};
static_assert(offsetof(HModel, Alternate) == 0xc4);
static_assert(offsetof(HModel, Name) == 0xc8);
static_assert(offsetof(HModel, Skeleton) == 0xe8);
static_assert(offsetof(HModel, Children) == 0xf0);
static_assert(offsetof(HModel, State) == 0x1a8);

// DynamicVectorClass reference array with 31-bit capacity.
struct ReferenceVector {
    void* VTable;
    void** Data;
    I32 Count;
    U32 Flags;
};
static_assert(offsetof(ReferenceVector, VTable) == 0x0);
static_assert(offsetof(ReferenceVector, Data) == 0x8);
static_assert(offsetof(ReferenceVector, Count) == 0x10);
static_assert(offsetof(ReferenceVector, Flags) == 0x14);

// alGraphicsDriver layout in 140142170, 1401427f0, 140141f70 and 140142d70.
struct Driver {
    U8 Pad_0[0x8];
    ReferenceVector Models;
    ReferenceVector Skeletons;
    U8 Pad_38[0x18];
    U64 TextureTableHeader;
    void* TextureSentinel;
    U8 Pad_60[0x48];
    char Directory[0x104];
    U8 LoadMissing;
    U8 Pad_1ad[0xb];
    String* SearchPaths;
    I32 SearchPathCount;
};
static_assert(offsetof(Driver, Models) == 0x8);
static_assert(offsetof(Driver, Skeletons) == 0x20);
static_assert(offsetof(Driver, TextureTableHeader) == 0x50);
static_assert(offsetof(Driver, TextureSentinel) == 0x58);
static_assert(offsetof(Driver, Directory) == 0xa8);
static_assert(offsetof(Driver, LoadMissing) == 0x1ac);
static_assert(offsetof(Driver, SearchPaths) == 0x1b8);
static_assert(offsetof(Driver, SearchPathCount) == 0x1c0);

// Texture source descriptor supplied by 140186330.
struct TextureSource {
    I32 MipShift;
    U8 Pad_4[0x4];
    const void* Data;
    U32 Bytes;
};
static_assert(offsetof(TextureSource, MipShift) == 0x0);
static_assert(offsetof(TextureSource, Data) == 0x8);
static_assert(offsetof(TextureSource, Bytes) == 0x10);

// alD3dTexture2D (RTTI 14081b480).
struct Texture {
    void* VTable;
    U8 Pad_8[0x8];
    void* Interface10;
    U8 Pad_18[0x8];
    String Name;
    U8 Pad_40[0x8];
    String Filename;
    U8 Managed;
    U8 Pad_69[0x7];
    TextureSource* Source;
    IDirect3DTexture9* Resource;
    U8 Flag80;
};
static_assert(offsetof(Texture, VTable) == 0x0);
static_assert(offsetof(Texture, Interface10) == 0x10);
static_assert(offsetof(Texture, Name) == 0x20);
static_assert(offsetof(Texture, Filename) == 0x48);
static_assert(offsetof(Texture, Managed) == 0x68);
static_assert(offsetof(Texture, Source) == 0x70);
static_assert(offsetof(Texture, Resource) == 0x78);
static_assert(offsetof(Texture, Flag80) == 0x80);

// Hash search output written by 14011f570 (two pointers).
struct HashResult {
    void* First;
    void* Found;
};
static_assert(offsetof(HashResult, First) == 0x0);
static_assert(offsetof(HashResult, Found) == 0x8);

// Texture hash node value at +30, loaded at 140142a09.
struct TextureNode {
    U8 Pad_0[0x30];
    void* Value;
};
static_assert(offsetof(TextureNode, Value) == 0x30);

// Moved name/reference insertion pair in 140142b30.
struct TextureEntry {
    String Name;
    void* Value;
};
static_assert(offsetof(TextureEntry, Name) == 0x0);
static_assert(offsetof(TextureEntry, Value) == 0x20);

template<class Fn> Fn Slot_YI(void* object, std::size_t index) {
    return reinterpret_cast<Fn>((*static_cast<void***>(object))[index]);
}
// RefCountClass slots 0/1: implementations 1401f92b0 / 1401f92c0 return eax.
U32 Retain_YI(void* p) { return Slot_YI<U32(*)(void*)>(p,0)(p); }
void Release_YI(void* p) { Slot_YI<U32(*)(void*)>(p,1)(p); }
void Assign_Reference_YI(void*& destination, void* value) {
    if(destination!=value) { if(destination) Release_YI(destination); destination=value; if(value) Retain_YI(value); }
}
void Delete_Loaded_YI(void* p) {
    // signature from call site 1401422eb (also 14014246a/524): rcx object, edx=1; slot 2.
    if(p) Slot_YI<void*(*)(void*,U32)>(p,2)(p,1);
}
U32 Thread_Id_YI() { return (*reimpl::at<DWORD(WINAPI*)()>(reimpl::Import::KERNEL32_GetCurrentThreadId))(); }
bool Suppressed_YI() { return Thread_Id_YI()==*engine::threading::Main_Id_Field<U32>() && *engine::graphics::Render_Pass_Active_Field<U8>()!=0; }
void Assign_Text_YI(String* s,const char* text) { leaf::Assign_String_TA(s,text,std::strlen(text)); }
I32 Truncate_YI(float x) { return _mm_cvtt_ss2si(_mm_set_ss(x)); }
float Round_Up_YI(float x) {
    const I32 integer=Truncate_YI(x);
    if(integer!=std::numeric_limits<I32>::min() && static_cast<float>(integer)!=x) {
        const U32 sign=static_cast<U32>(_mm_movemask_ps(_mm_set1_ps(x)))&1;
        return static_cast<float>(static_cast<I32>(static_cast<U32>(integer)+(sign^1)));
    }
    return x;
}
void Push_Particle_YI(Vector<void*>* list,void* object,void** local) {
    if(list->Last!=list->End) { *list->Last=object; if(object) Retain_YI(object); ++list->Last; }
    else leaf::Insert_Reference_SV(list,list->Last,local);
}
void Push_Child_YI(Vector<Child>* list,Child* child) {
    if(list->Last!=list->End) { list->Last->Index=child->Index; list->Last->Object=child->Object; Retain_YI(child->Object); ++list->Last; }
    else leaf::Insert_Indexed_Reference_Reallocate_TD(list,list->Last,child);
}
} // namespace

namespace leaf {











std::uint64_t Add_Particles_YI(void* self) {
    if(Suppressed_YI()) return 0xffffffffULL;
    auto* p=static_cast<ParticleGroup*>(self);
    std::unique_ptr<engine::graphics::Particles> pending(new engine::graphics::Particles(self));
    void* object=pending.get();
    const auto index=static_cast<std::int64_t>(p->ParticlesList.Last-p->ParticlesList.First);
    leaf::Set_Inner_410_And_Refresh(object,static_cast<U32>(index));
    void* local=object;
    // signature from call sites 14017281a/834/855: rcx object, slots 0/1.
    if(object) Retain_YI(object);
    pending.release(); // The temporary reference now owns the particle.
    try { Push_Particle_YI(&p->ParticlesList,object,&local); }
    catch(...) { if(object) Release_YI(object); throw; }
    if(object) Release_YI(object);
    Sort_Particle_Pointers_VP(p->ParticlesList.First,p->ParticlesList.Last,p->ParticlesList.Last-p->ParticlesList.First,static_cast<U8>(reinterpret_cast<UP>(local)));
    Select_Item_NT(self,static_cast<I32>(index));
    return static_cast<U64>(p->ParticlesList.Last-p->ParticlesList.First);
}
REIMPL_REPLACE(0x140172790,leaf::Add_Particles_YI);

// The original forwards an unwritten home slot on the no-particle path.
#pragma warning(push)
#pragma warning(disable:4701 4703)
bool Load_Particle_Group_YI(void* self,ChunkReaderClass* reader) {
    auto* p=static_cast<ParticleGroup*>(self);
    alParticleGroup_Clear_PA(self,0);
    U8 all=1,recognized=1;
    void* local; // Unwritten home slot is passed to the sort only; user ruling 2026-10-29.
    bool opened=reader->Open_Chunk();
    while(opened && recognized) {
        if(reader->Cur_Chunk_Id()==0x700) {
            std::unique_ptr<engine::graphics::Particles> pending(new engine::graphics::Particles(self));
            void* object=pending.get();
            Load_Render_Definition_WP(object,reader);
            local=object;
            // signature from call sites 140171f51/85/b0: rcx reference, slots 0/1.
            if(object) Retain_YI(object);
            pending.release();
            try { Push_Particle_YI(&p->ParticlesList,object,&local); }
            catch(...) { if(object) Release_YI(object); throw; }
            recognized=1;
            if(object) Release_YI(object);
        } else recognized=0;
        all&=static_cast<U8>(reader->Close_Chunk());
        opened=reader->Open_Chunk();
    }
    if(p->ParticlesList.Last!=p->ParticlesList.First) {
        Sort_Particle_Pointers_VP(p->ParticlesList.First,p->ParticlesList.Last,p->ParticlesList.Last-p->ParticlesList.First,static_cast<U8>(reinterpret_cast<UP>(local)));
        for(U32 i=0;static_cast<U64>(i)<static_cast<U64>(p->ParticlesList.Last-p->ParticlesList.First);++i) {
            leaf::Relink_Inner_1108_1110(p->ParticlesList.First[i]);
            leaf::Reset_Flag_194_If_Pending(p->ParticlesList.First[i]);
        }
        if(!Suppressed_YI()) {
            for(U32 i=0;static_cast<U64>(i)<static_cast<U64>(p->ParticlesList.Last-p->ParticlesList.First);++i) {
                auto* object=static_cast<Particles*>(p->ParticlesList.First[i]);
                if(!object->Flag1bd && object->Definition->Linked) leaf::Init_Vectors_1c4_1d0(object);
            }
        }
    }
    if(!p->Flag2a4 && p->Flag2a5) p->Flag2a5=0;
    if(!Suppressed_YI()) {
        for(U32 i=0;static_cast<U64>(i)<static_cast<U64>(p->ParticlesList.Last-p->ParticlesList.First);++i) {
            // Definition's dirty byte at +414 is named by the local view below.
            struct DirtyDefinition { U8 Pad[0x414]; U8 Dirty; };
            static_assert(offsetof(DirtyDefinition,Dirty)==0x414);
            auto* object=static_cast<Particles*>(p->ParticlesList.First[i]);
            reinterpret_cast<DirtyDefinition*>(object->Definition)->Dirty=1;
        }
    }
    Select_Item_NT(self,-1);
    return all!=0 && recognized!=0;
}
REIMPL_REPLACE(0x140171eb0,leaf::Load_Particle_Group_YI);
#pragma warning(pop)

void* Construct_Emitter_YI(void* self) {
    Construct_Al_Renderable_LK(self);
    auto* p=static_cast<Emitter*>(self);
    engine::graphics::Install_Emitter_Tables(self);
    
    
    p->Current=nullptr; p->Group=nullptr;
    try {
    std::unique_ptr<void,decltype(&foundation::Deallocate)> block(foundation::Allocate(0x340),foundation::Deallocate);
    void* group=Construct_Particle_Group_QI(block.get());
    // signature from call sites 14013b89a/8af/8cf/911/926: rcx reference, slots 1/0.
    Assign_Reference_YI(p->Group,group);
    block.release();
    alParticleGroup_Set_Parent_PA(p->Group,self);
    if(p->Current) { Release_YI(p->Current); p->Current=nullptr; }
    if(!*engine::graphics::Particle_Override_Field()) {
        Add_Particles_YI(p->Group);
        void* value=Get_Current_Particles(p->Group);
        Assign_Reference_YI(p->Current,value);
    }
    p->Value2dc=0; p->Source[0]=0; p->Zero2f0=0;
    p->Enabled=1; p->Flag2ed=1;
    return self;
    } catch(...) {
        if(p->Current) { Release_YI(p->Current); p->Current=nullptr; }
        if(p->Group) {
            // A failed constructor has no published scene owner; do not pool.
            alParticleGroup_Clear_PA(p->Group,0);
            Release_YI(p->Group); p->Group=nullptr;
        }
        Destroy_Al_Renderable_LK(self);
        throw;
    }
}
REIMPL_REPLACE(0x14013b820,leaf::Construct_Emitter_YI);

bool Load_Emitter_YI(void* self,ChunkReaderClass* reader) {
    auto* p=static_cast<Emitter*>(self);
    U8 all=1,group_ok=1;
    while(reader->Open_Chunk()) {
        switch(reader->Cur_Chunk_Id()) {
        case 0: {
            String name; name.Pointer=nullptr; name.Size=0; name.Capacity=15;
            reader->Read_String(reinterpret_cast<std::string*>(&name),nullptr);
            U32 i=0;
            while(static_cast<U64>(i)<name.Size) { p->Name[i]=name.c_str()[i]; ++i; }
            p->Name[i]=0;
            game_stl::Tidy(&name);
            break;
        }
        case 1: reader->Read(&p->Value2dc,4,nullptr); break;
        case 2: reader->Read(&p->Flag2ed,1,nullptr); break;
        case 0x800: group_ok&=static_cast<U8>(Load_Particle_Group_YI(p->Group,reader)); break;
        default: break;
        }
        all&=static_cast<U8>(reader->Close_Chunk());
    }
    return all!=0 && group_ok!=0;
}
REIMPL_REPLACE(0x14013bcd0,leaf::Load_Emitter_YI);

std::uint32_t Load_Asset_File_YI(void* self,const char* name) {
    if(!name) return 0;
    auto* p=static_cast<Driver*>(self);
    std::string filename(name);
    FileClass file;
    const engine::simulation::Work_Profile::Sample open_time;
    bool opened=file.FileClass::Open_Name(filename.c_str(),0,false,false);
    if(!opened) {
        for(I32 i=0;i<p->SearchPathCount;++i) {
            filename.assign(p->SearchPaths[i].c_str()).append(name);
            if(file.FileClass::Open_Name(filename.c_str(),0,false,false)) { opened=true; break; }
        }
    }
    open_time.Finish(engine::simulation::Work_Profile::AssetOpen);
    U32 result=0;
    if(opened) {
        // RAMFileClass is 0xa0 bytes (rsp+100 .. rsp+1a0); ChunkReaderClass 0x38.
        const engine::simulation::Work_Profile::Sample read_time;
        RAMFileClass memory(name);
        memory.Copy_From_File(&file);
        file.FileClass::Close();
        read_time.Finish(engine::simulation::Work_Profile::AssetRead);
        ChunkReaderClass reader(&memory);
        result=Load_Asset_Chunks_YI(self,&reader,filename.c_str())?1U:0U;
        memory.RAMFileClass::Close();
        // Reader is destroyed first, then memory, then file, matching the original.
    }
    return result;
}
REIMPL_REPLACE(0x140141f70,leaf::Load_Asset_File_YI);

void* Find_Load_Model_YI(void* self,const char* name) {
    if(!name || !*name) return nullptr;
    auto* p=static_cast<Driver*>(self);
    char normalized[0x400];
    Normalize_Asset_Basename_BY(normalized,name);
    const engine::simulation::Work_Profile::Sample find_time;
    void* model=Clone_Renderable_By_Name_PG(self,normalized);
    find_time.Finish(engine::simulation::Work_Profile::AssetClone);
    if(!model && p->LoadMissing==1) {
        U32 loaded=Load_Asset_File_YI(self,name);
        if(!static_cast<U8>(loaded)) {
            const std::string filename=std::string(p->Directory)+normalized+".ALO";
            loaded=Load_Asset_File_YI(self,filename.c_str());
        }
        if(static_cast<U8>(loaded)) {
            const engine::simulation::Work_Profile::Sample clone_time;
            model=Clone_Renderable_By_Name_PG(self,normalized);
            clone_time.Finish(engine::simulation::Work_Profile::AssetClone);
        }
    }
    return model;
}
REIMPL_REPLACE(0x140142d70,leaf::Find_Load_Model_YI);

bool Load_HModel_YI(void* self,ChunkReaderClass* reader,const void* context) {
 if(!self||!reader)return false;
 auto resolve=[](void*,const char* name)->engine::graphics::Renderable*{return static_cast<engine::graphics::Renderable*>(Find_Load_Model_YI(*engine::graphics::Asset_Manager_Field<void*>(),name));};
 return SUCCEEDED(engine::graphics::Load_Hierarchy(*static_cast<engine::graphics::Hierarchy_Model*>(self),*reader,context,resolve));
}
REIMPL_REPLACE(0x14012b920,leaf::Load_HModel_YI);

bool Load_Asset_Chunks_YI(void* self,ChunkReaderClass* reader,const char* path) {
    auto* p=static_cast<Driver*>(self);
    char drive[8],directory[0x100],basename[0x400],temporary[0x400];
    foundation::Split_Path(path,drive,directory,static_cast<char*>(nullptr),static_cast<char*>(nullptr));
    std::strcpy(p->Directory,drive); std::strcat(p->Directory,directory);
    engine::graphics::Asset_Load_Scope context_scope;auto& context=context_scope.Get();
    Normalize_Asset_Basename_BY(basename,path);
    context.Name=basename;
    std::unique_ptr<engine::animation::Skeleton> source_skeleton;
    while(reader->Open_Chunk()) {
        const U32 id=reader->Cur_Chunk_Id();
        void* object=nullptr;
        switch(id) {
        case 0x200: {
            engine::animation::Skeleton* next=nullptr;
            if(SUCCEEDED(engine::animation::Create_Loaded_Skeleton(*reader,&next))){source_skeleton.reset(next);engine::graphics::Set_Load_Skeleton(&context,next);}
            break;
        }
        case 0x300: {
            engine::animation::Load_Animation_Into_Context(nullptr,reader,&context);
            break;
        }
        case 0x400: {
            Create_Load_Renderable_Mesh_WS(nullptr,reader,&context);
            break;
        }
        case 0x600: {
            auto hierarchy=std::make_unique<engine::graphics::Hierarchy_Model>();
            if(Load_HModel_YI(hierarchy.get(),reader,&context)){engine::graphics::Set_Load_Root(&context,hierarchy.get());hierarchy.release();}
            break;
        }
        case 0x900: {
            std::unique_ptr<void,decltype(&foundation::Deallocate)> block(foundation::Allocate(0x2f8),foundation::Deallocate);
            object=Construct_Emitter_YI(block.get());
            block.release();
            std::unique_ptr<void,decltype(&Delete_Loaded_YI)> pending(object,Delete_Loaded_YI);
            if(Load_Emitter_YI(object,reader)) {
                engine::graphics::Add_Load_Emitter(&context,object);
                // The load context has retained the completed emitter.
                pending.release();
                std::strcpy(static_cast<Emitter*>(object)->Source,reader->Get_Filename());
            } else pending.reset();
            std::strcpy(temporary,path);
            for(I32 i=static_cast<I32>(std::strlen(temporary))-1;i>=0;--i) {
                if(temporary[i]=='.') { temporary[i]=0; break; }
            }
            std::strcpy(basename,temporary);
            ::_strlwr(basename);
            std::strcat(basename,".alo");
            if(engine::graphics::Load_Emitter_Count(&context)>0) {
                void* emitter=engine::graphics::Get_Load_Emitter(&context,0);
                std::strcpy(static_cast<Emitter*>(emitter)->Source,basename);
            }
            break;
        }
        case 0x1000: {
            engine::animation::Load_Animation_Into_Context(nullptr,reader,&context);
            break;
        }
        case 0x1300: {
            engine::graphics::Load_Context_Light(&context,*reader);
            break;
        }
        default: break;
        }
        reader->Close_Chunk();
    }
    engine::graphics::Publish_Load_Context(*static_cast<engine::graphics::Asset_Manager*>(self),context);
    context_scope.Clear();
    return true;
}
REIMPL_REPLACE(0x140142170,leaf::Load_Asset_Chunks_YI);
} // namespace leaf
