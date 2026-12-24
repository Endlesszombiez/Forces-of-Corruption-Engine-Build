#include "game/ai/travel_paths.hpp"
#include "game/modes/terrain_grid.hpp"
#include "game/ability/ability_runtime.hpp"
#include "game/leaf/leaf_in/leaf_api_in.hpp"
#include "game/story/event_runtime.hpp"
#include "game/camera/motion_runtime.hpp"
#include "game/camera/random.hpp"
#include "game/foundation/trigonometry.hpp"
#include "game/foundation/math_runtime.hpp"
// Recovery group OL. Original names unknown unless an RTTI name is given.
#include "core/hook.hpp"
#include "game/leaf/leaf_ol/leaf_api_ol.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_kr/leaf_api_kr.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_of/leaf_api_of.hpp"
#include "game/leaf/leaf_ge/leaf_api_ge.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/foundation/dword_pair_chunk.hpp"
#include "game/foundation/identity_map.hpp"
#include "game/foundation/random_hash.hpp"
#include "game/collision/collision_common.hpp"
#include "game/anim/animation_bits.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include "game/datapack/dp_f/locomotor_data_pack.hpp"
#include "game/statics/msvc_stl.hpp"
#include <bit>
#include <cmath>
#include <cstring>
#include <emmintrin.h>

namespace {
using game_stl::String;
template<class T> using Vector = game_stl::Vector<T>;
#define OL_FIELD(T, F, O) static_assert(offsetof(T, F) == O)
struct Vec3OL { float X, Y, Z; };
OL_FIELD(Vec3OL,X,0); OL_FIELD(Vec3OL,Y,4); OL_FIELD(Vec3OL,Z,8);
static_assert(sizeof(Vec3OL)==12);
struct TypeIdOL { std::uint8_t Unknown[0x11c]; std::uint32_t Id; };
OL_FIELD(TypeIdOL,Id,0x11c);
// 0x1404958c0 serializes byte flags, dwords, a type ID and three dynamic arrays.
struct SaveRecordOL {
    std::uint8_t Flag0, Flag1, Unknown2[2];
    std::uint32_t Word4, Word8, WordC, Word10, Word14, Word18;
    std::uint8_t Unknown1C[4]; TypeIdOL* Type;
    std::uint8_t Flag28, Unknown29[7];
    DynamicVectorClass<std::uint64_t> Values30, Values48;
    DynamicVectorClass<std::uint32_t> Values60;
};
OL_FIELD(SaveRecordOL,Flag0,0); OL_FIELD(SaveRecordOL,Flag1,1);
OL_FIELD(SaveRecordOL,Word4,4); OL_FIELD(SaveRecordOL,Word8,8); OL_FIELD(SaveRecordOL,WordC,12);
OL_FIELD(SaveRecordOL,Word10,16); OL_FIELD(SaveRecordOL,Word14,20); OL_FIELD(SaveRecordOL,Word18,24);
OL_FIELD(SaveRecordOL,Type,0x20); OL_FIELD(SaveRecordOL,Flag28,0x28);
OL_FIELD(SaveRecordOL,Values30,0x30); OL_FIELD(SaveRecordOL,Values48,0x48); OL_FIELD(SaveRecordOL,Values60,0x60);
struct PlanEntryOL {
    std::uint8_t Unknown0[8]; TypeIdOL* Type;
    std::uint32_t Word10; std::int32_t Pair14[2]; std::uint32_t Word1C;
    std::uint32_t Unknown20, Word24, Word28, Word2C;
};
OL_FIELD(PlanEntryOL,Type,8); OL_FIELD(PlanEntryOL,Word10,0x10); OL_FIELD(PlanEntryOL,Pair14,0x14);
OL_FIELD(PlanEntryOL,Word1C,0x1c); OL_FIELD(PlanEntryOL,Word24,0x24); OL_FIELD(PlanEntryOL,Word28,0x28); OL_FIELD(PlanEntryOL,Word2C,0x2c);
struct PlanNodeOL { PlanNodeOL* Next; PlanNodeOL* Prev; TypeIdOL* Type; std::uint8_t TimedMap[0x20]; };
OL_FIELD(PlanNodeOL,Next,0); OL_FIELD(PlanNodeOL,Type,0x10); OL_FIELD(PlanNodeOL,TimedMap,0x18);
struct PlanOL {
    Vector<PlanEntryOL*> Entries[2]; std::uint32_t Word30; std::uint8_t Unknown34[12];
    PlanNodeOL* Head40; std::uint8_t Unknown48[0x38]; PlanNodeOL* Head80;
};
OL_FIELD(PlanOL,Entries,0); OL_FIELD(PlanOL,Word30,0x30); OL_FIELD(PlanOL,Head40,0x40); OL_FIELD(PlanOL,Head80,0x80);
struct MotionSaveOL {
    std::uint8_t Unknown0[0x10]; std::uint64_t Reference10;
    std::uint32_t Word18, Word1C; std::uint64_t Reference20;
    Vec3OL Position; std::uint32_t Word34, Word38; std::uint8_t Unknown3C[4];
    Vector<std::uint32_t> Words40; Vector<std::uint64_t> References58;
    Vector<Vec3OL> Positions70; Vector<std::uint32_t> Words88, WordsA0;
};
OL_FIELD(MotionSaveOL,Reference10,0x10); OL_FIELD(MotionSaveOL,Word18,0x18); OL_FIELD(MotionSaveOL,Word1C,0x1c);
OL_FIELD(MotionSaveOL,Reference20,0x20); OL_FIELD(MotionSaveOL,Position,0x28); OL_FIELD(MotionSaveOL,Word34,0x34); OL_FIELD(MotionSaveOL,Word38,0x38);
OL_FIELD(MotionSaveOL,Words40,0x40); OL_FIELD(MotionSaveOL,References58,0x58); OL_FIELD(MotionSaveOL,Positions70,0x70); OL_FIELD(MotionSaveOL,Words88,0x88); OL_FIELD(MotionSaveOL,WordsA0,0xa0);
struct NamedObjectOL { std::uint8_t Unknown[0x20]; String Name; };
OL_FIELD(NamedObjectOL,Name,0x20);
struct ChildChunkOL { std::uint8_t Unknown[0x28]; std::uint32_t Words[7]; std::uint8_t Flag; std::uint8_t Pad45[3]; std::uint64_t Reference; };
OL_FIELD(ChildChunkOL,Words,0x28); OL_FIELD(ChildChunkOL,Flag,0x44); OL_FIELD(ChildChunkOL,Reference,0x48);
struct NamedSaveOL {
    std::uint8_t Unknown0[0x30]; NamedObjectOL* Object;
    std::uint32_t Word38, Word3C, Unknown40, Word44, Word48, Word4C, Word50, Word54, Word58, Word5C, Word60;
    std::uint8_t Unknown64[4]; Vector<ChildChunkOL*> Children;
};
OL_FIELD(NamedSaveOL,Object,0x30); OL_FIELD(NamedSaveOL,Word38,0x38); OL_FIELD(NamedSaveOL,Word3C,0x3c); OL_FIELD(NamedSaveOL,Word44,0x44);
OL_FIELD(NamedSaveOL,Word48,0x48); OL_FIELD(NamedSaveOL,Word4C,0x4c); OL_FIELD(NamedSaveOL,Word50,0x50); OL_FIELD(NamedSaveOL,Word54,0x54);
OL_FIELD(NamedSaveOL,Word58,0x58); OL_FIELD(NamedSaveOL,Word5C,0x5c); OL_FIELD(NamedSaveOL,Word60,0x60); OL_FIELD(NamedSaveOL,Children,0x68);
struct AnimationSaveOL {
    std::uint8_t Unknown0[0x10]; std::uint64_t Reference;
    std::uint8_t Unknown18[0x90]; Vector<void*> ObjectLists[5];
    std::uint8_t Unknown120[0x60]; AnimationBits Bits[5]; std::uint32_t State[11];
};
OL_FIELD(AnimationSaveOL,Reference,0x10); OL_FIELD(AnimationSaveOL,ObjectLists,0xa8); OL_FIELD(AnimationSaveOL,Bits,0x180); OL_FIELD(AnimationSaveOL,State,0x1d0);
// Chunk results are accumulated with bitwise AND, without short circuiting.
bool MicroOL(ChunkWriterClass* w, std::uint8_t id, const void* p, std::int32_t n) {
    bool ok=w->Begin_Micro_Chunk(id); ok=ok & w->Write(p,n,nullptr); return ok & w->End_Micro_Chunk();
}
template<class T> bool SaveDynamicOL(ChunkWriterClass* w,std::uint32_t id,DynamicVectorClass<T>& v) {
    const auto count=v.ActiveCount; bool ok=w->Begin_Chunk(id);
    for(std::int32_t i=0;i<count;++i) { ok=ok & w->Begin_Micro_Chunk(4); ok=ok & w->Write(v.Vector+i,sizeof(T),nullptr); ok=ok & w->End_Micro_Chunk(); }
    return ok & w->End_Chunk();
}
template<class T> bool SaveVectorOL(ChunkWriterClass* w,std::uint32_t id,Vector<T>& v) {
    const auto count=static_cast<std::uint32_t>(v.Last-v.First); bool ok=w->Begin_Chunk(id);
    for(std::uint64_t i=0;i<count;++i) { ok=ok & w->Begin_Micro_Chunk(3); ok=ok & w->Write(v.First+i,sizeof(T),nullptr); ok=ok & w->End_Micro_Chunk(); }
    return ok & w->End_Chunk();
}
// Copies the full inline buffer, as the inlined MSVC copy constructor does.
void CopyStringOL(String* out,const String* src) {
    out->Size=src->Size;
    if(src->Size<16) { std::memcpy(out->Buffer,src->c_str(),16); out->Capacity=15; }
    else { const auto cap=(src->Size|15ULL)>0x7fffffffffffffffULL?0x7fffffffffffffffULL:(src->Size|15ULL);
        out->Pointer=static_cast<char*>(game_stl::Allocate_Bytes(cap+1)); out->Capacity=cap;
        std::memcpy(out->Pointer,src->c_str(),src->Size+1); }
}
}
namespace leaf {
bool Save_Flags_And_Arrays_OL(void* object,ChunkWriterClass* w) {
    auto* s=static_cast<SaveRecordOL*>(object); bool ok=w->Begin_Chunk(1);
    ok=ok & MicroOL(w,7,&s->Flag0,1); ok=ok & MicroOL(w,8,&s->Flag1,1); ok=ok & MicroOL(w,9,&s->Flag28,1);
    ok=ok & MicroOL(w,0x13,&s->WordC,4); ok=ok & MicroOL(w,10,&s->Word4,4); ok=ok & MicroOL(w,11,&s->Word8,4);
    ok=ok & MicroOL(w,12,&s->Word10,4); ok=ok & MicroOL(w,13,&s->Word14,4); ok=ok & MicroOL(w,14,&s->Word18,4);
    const std::uint32_t id=s->Type?s->Type->Id:0; ok=ok & MicroOL(w,15,&id,4); ok=ok & w->End_Chunk();
    ok=ok & w->Begin_Chunk(0); ok=ok & SaveDynamicOL(w,0x12,s->Values60); ok=ok & SaveDynamicOL(w,0x10,s->Values30);
    ok=ok & SaveDynamicOL(w,0x11,s->Values48); return ok & w->End_Chunk();
}
REIMPL_REPLACE(0x1404958c0,leaf::Save_Flags_And_Arrays_OL);
std::uint32_t Save_Plan_Collections_OL(void* object,ChunkWriterClass* w) {
    auto* s=static_cast<PlanOL*>(object); bool ok=w->Begin_Chunk(0); ok=ok & MicroOL(w,1,&s->Word30,4); ok=ok & w->End_Chunk();
    for(std::int32_t which=2;which<4;++which) {
        ok=ok & w->Begin_Chunk(2); ok=ok & w->Begin_Chunk(3); ok=ok & MicroOL(w,4,&which,4); ok=ok & w->End_Chunk();
        auto& v=s->Entries[which-2];
        for(std::uint32_t i=0;static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(v.Last-v.First);++i) {
            auto* e=v.First[i]; ok=ok & w->Begin_Chunk(5); const std::uint32_t id=e->Type?e->Type->Id:0;
            ok=ok & MicroOL(w,6,&id,4); ok=ok & MicroOL(w,7,&e->Word10,4); ok=ok & foundation::save_dword_pair(e->Pair14,w,0x15);
            ok=ok & MicroOL(w,9,&e->Word1C,4); ok=ok & MicroOL(w,10,&e->Word28,4); ok=ok & MicroOL(w,11,&e->Word24,4);
            ok=ok & MicroOL(w,12,&e->Word2C,4); ok=ok & w->End_Chunk();
        }
        ok=ok & w->End_Chunk();
    }
    auto saveList=[&](PlanNodeOL*& head,std::uint32_t chunk) {
        for(auto* n=head->Next;n!=head;n=n->Next) {
            ok=ok & w->Begin_Chunk(chunk); ok=ok & w->Begin_Chunk(chunk+1); const std::uint32_t id=n->Type?n->Type->Id:0;
            ok=ok & MicroOL(w,static_cast<std::uint8_t>(chunk+2),&id,4); ok=ok & w->End_Chunk(); ok=ok & w->Begin_Chunk(chunk+3);
            Save_Timed_Record_Map_KX(n->TimedMap,w); // Original deliberately ignores this result.
            ok=ok & w->End_Chunk(); ok=ok & w->End_Chunk();
        }
    };
    saveList(s->Head40,13); saveList(s->Head80,17); return ok;
}
REIMPL_REPLACE(0x140497d10,leaf::Save_Plan_Collections_OL);
bool Save_Motion_Collections_OL(void* object,ChunkWriterClass* w) {
    auto* s=static_cast<MotionSaveOL*>(object); bool ok=w->Begin_Chunk(0); void* identity=object;
    ok=ok & MicroOL(w,1,&identity,8); foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
    ok=ok & MicroOL(w,2,&s->Reference10,8); ok=ok & MicroOL(w,3,&s->Word18,4); ok=ok & MicroOL(w,4,&s->Reference20,8);
    ok=ok & MicroOL(w,5,&s->Word1C,4); ok=ok & MicroOL(w,6,&s->Position,12); ok=ok & MicroOL(w,7,&s->Word34,4); ok=ok & MicroOL(w,8,&s->Word38,4);
    ok=ok & w->End_Chunk(); ok=ok & w->Begin_Chunk(9); ok=ok & SaveVectorOL(w,10,s->Words40); ok=ok & SaveVectorOL(w,11,s->References58);
    ok=ok & SaveVectorOL(w,12,s->Positions70); ok=ok & SaveVectorOL(w,13,s->Words88); ok=ok & SaveVectorOL(w,14,s->WordsA0); return ok & w->End_Chunk();
}
REIMPL_REPLACE(0x140658a80,leaf::Save_Motion_Collections_OL);
std::uint32_t Save_Named_Children_OL(void* object,ChunkWriterClass* w) {
    auto* s=static_cast<NamedSaveOL*>(object); String intermediate, name;
    if(s->Object) Copy_String_Construct(&intermediate,&s->Object->Name);
    else { intermediate.Pointer=nullptr; intermediate.Size=0; intermediate.Capacity=15; }
    CopyStringOL(&name,&intermediate); if(intermediate.Capacity>=16) game_stl::Deallocate_Bytes(intermediate.Pointer,intermediate.Capacity+1);
    bool ok=w->Begin_Chunk(17); ok=ok & w->Begin_Micro_Chunk(18); ok=ok & w->Write_String(name.c_str(),nullptr); ok=ok & w->End_Micro_Chunk();
    ok=ok & MicroOL(w,19,&s->Word3C,4); ok=ok & MicroOL(w,20,&s->Word44,4); ok=ok & MicroOL(w,21,&s->Word48,4);
    ok=ok & MicroOL(w,22,&s->Word54,4); ok=ok & MicroOL(w,23,&s->Word58,4); ok=ok & MicroOL(w,24,&s->Word4C,4);
    ok=ok & MicroOL(w,25,&s->Word50,4); ok=ok & MicroOL(w,26,&s->Word5C,4); ok=ok & MicroOL(w,27,&s->Word60,4); ok=ok & MicroOL(w,28,&s->Word38,4);
    ok=ok & w->End_Chunk(); ok=ok & w->Begin_Chunk(29);
    for(auto** p=s->Children.First;p!=s->Children.Last;++p) ok=ok & reimpl::original<bool(*)(ChildChunkOL*,ChunkWriterClass*)>(0x140615210)(*p,w);
    ok=ok & w->End_Chunk(); if(name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1); return ok;
}
REIMPL_REPLACE(0x140614d60,leaf::Save_Named_Children_OL);
// Reachability caches persist ordered region positions, not process pointers.
// A missing entry has the native sentinel in all three coordinates.
bool Save_Region_List_OL(void*,ChunkWriterClass* writer,std::uint32_t tag,Vector<void*>* regions) {
    bool ok=writer->Begin_Chunk(tag);
    for(auto** p=regions->First;p!=regions->Last;++p) {
        const std::uint32_t missing[3]{0x5d5e0b6b,0x5d5e0b6b,0x5d5e0b6b};
        const void* point=*p?static_cast<const char*>(*p)+0x30:static_cast<const void*>(missing);
        ok=MicroOL(writer,14,point,12) & ok;
    }
    return writer->End_Chunk() & ok;
}
REIMPL_REPLACE(0x1407405e0,leaf::Save_Region_List_OL);
bool Save_Animation_Collections_OL(void* object,ChunkWriterClass* w) {
    auto* s=static_cast<AnimationSaveOL*>(object); bool ok=w->Begin_Chunk(0); void* identity=object;
    ok=ok & MicroOL(w,1,&identity,8); foundation::note_saved_identity(reinterpret_cast<std::uint64_t>(identity));
    ok=ok & MicroOL(w,2,&s->Reference,8); ok=ok & MicroOL(w,3,s->State,0x2c); ok=ok & w->End_Chunk();
    for(std::uint32_t i=0;i<5;++i) ok=ok & Save_Region_List_OL(object,w,i+4,&s->ObjectLists[i]);
    for(std::uint32_t i=0;i<5;++i) {
        ok=ok & w->Begin_Chunk(i+9); const auto count=s->Bits[i].BitCount; ok=ok & MicroOL(w,7,&count,4);
        ok=ok & w->Begin_Micro_Chunk(8); const auto bytes=animation_bits_bytes(&s->Bits[i]); const auto data=animation_bits_data(&s->Bits[i]);
        ok=ok & w->Write(data,bytes,nullptr); ok=ok & w->End_Micro_Chunk(); ok=ok & w->End_Chunk();
    }
    return ok;
}
REIMPL_REPLACE(0x14073ffa0,leaf::Save_Animation_Collections_OL);
}

namespace {
// Constructor 0x14044fbf0: two names, seven vectors, sixteen names, two
// vectors and a DynamicVectorClass<DynamicVectorClass<std::string>>.
struct ConfigOL {
    String Names0[2]; Vector<String> Lists40[7]; String NamesE8[16];
    Vector<String> List2E8, List300; DynamicVectorClass<DynamicVectorClass<String>> Nested;
    String Name330; std::uint32_t Word350; std::uint8_t Unknown354[4]; String Names358[3];
    std::uint8_t EnabledA,EnabledB,Flag3BA,Unknown3BB; std::uint32_t State[4];
    std::uint8_t Unknown3CC[4]; String Name3D0; std::uint8_t Flag3F0,Unknown3F1[3]; float Scalar;
};
OL_FIELD(ConfigOL,Names0,0); OL_FIELD(ConfigOL,Lists40,0x40); OL_FIELD(ConfigOL,NamesE8,0xe8);
OL_FIELD(ConfigOL,List2E8,0x2e8); OL_FIELD(ConfigOL,List300,0x300); OL_FIELD(ConfigOL,Nested,0x318);
OL_FIELD(ConfigOL,Name330,0x330); OL_FIELD(ConfigOL,Word350,0x350); OL_FIELD(ConfigOL,Names358,0x358);
OL_FIELD(ConfigOL,EnabledA,0x3b8); OL_FIELD(ConfigOL,EnabledB,0x3b9); OL_FIELD(ConfigOL,Flag3BA,0x3ba); OL_FIELD(ConfigOL,State,0x3bc);
OL_FIELD(ConfigOL,Name3D0,0x3d0); OL_FIELD(ConfigOL,Flag3F0,0x3f0); OL_FIELD(ConfigOL,Scalar,0x3f4);
void InitStringOL(String& s) { s.Pointer=nullptr; s.Size=0; s.Capacity=15; }
void ClearStringOL(String& s) { s.Size=0; const_cast<char*>(s.c_str())[0]=0; }
void ClearStringsOL(Vector<String>& v) {
    auto* last=v.Last;
    for(auto* p=v.First;p!=last;++p) game_stl::Tidy(p);
    v.Last=v.First;
}
struct NameRefsOL { void* VTable; void* Data; std::uint64_t Counts; std::uint8_t Flag; std::uint8_t Unknown19[7]; };
OL_FIELD(NameRefsOL,VTable,0); OL_FIELD(NameRefsOL,Data,8); OL_FIELD(NameRefsOL,Counts,16); OL_FIELD(NameRefsOL,Flag,24);
static_assert(sizeof(NameRefsOL)==0x20);
struct PairOL { std::uint64_t First,Second; };
OL_FIELD(PairOL,First,0); OL_FIELD(PairOL,Second,8);
// RTTI: SpecialAbilityDataClass, primary table 0x140899bd8,
// secondary table 0x140899bf8. Fields follow constructor stores.
struct AbilityOL {
    void* VTable; void* SecondaryTable; std::uint32_t Word10; std::uint8_t Unknown14[4];
    std::uint32_t Word18; std::uint8_t Flag1C,Unknown1D[3]; std::uint64_t Reference20;
    std::uint32_t Word28; std::uint8_t Flag2C,Unknown2D[3]; std::uint64_t Reference30;
    NameRefsOL Names38; PairOL Pair58; String Name68; std::uint8_t Unknown88[8]; PairOL Pair90;
    std::uint64_t OneA0; std::uint32_t WordA8; float Factors[13]; std::uint8_t FlagsE0[4],UnknownE4[4];
    NameRefsOL NamesE8; float MinusOne; std::uint8_t Enabled10C,Unknown10D[3];
    Vector<String> Names110; String Armor,Damage; std::uint32_t Word168,Word16C;
    // Layout only: SFX constructors must run explicitly, in original order.
    PairOL Sounds[4]; std::uint8_t Unknown1B0,Enabled1B1,Unknown1B2[2]; std::uint32_t State1B4[2]; std::uint8_t Unknown1BC[4];
    String Names1C0[3]; std::uint8_t Flag220,Unknown221[3]; std::uint32_t Word224; String Name228;
    std::uint8_t Unknown248[4]; std::uint8_t Flag24C;
};
OL_FIELD(AbilityOL,VTable,0); OL_FIELD(AbilityOL,SecondaryTable,8); OL_FIELD(AbilityOL,Word10,0x10); OL_FIELD(AbilityOL,Word18,0x18);
OL_FIELD(AbilityOL,Flag1C,0x1c); OL_FIELD(AbilityOL,Reference20,0x20); OL_FIELD(AbilityOL,Word28,0x28); OL_FIELD(AbilityOL,Flag2C,0x2c); OL_FIELD(AbilityOL,Reference30,0x30);
OL_FIELD(AbilityOL,Names38,0x38); OL_FIELD(AbilityOL,Pair58,0x58); OL_FIELD(AbilityOL,Name68,0x68); OL_FIELD(AbilityOL,Pair90,0x90);
OL_FIELD(AbilityOL,OneA0,0xa0); OL_FIELD(AbilityOL,WordA8,0xa8); OL_FIELD(AbilityOL,Factors,0xac); OL_FIELD(AbilityOL,FlagsE0,0xe0);
OL_FIELD(AbilityOL,NamesE8,0xe8); OL_FIELD(AbilityOL,MinusOne,0x108); OL_FIELD(AbilityOL,Enabled10C,0x10c); OL_FIELD(AbilityOL,Names110,0x110);
OL_FIELD(AbilityOL,Armor,0x128); OL_FIELD(AbilityOL,Damage,0x148); OL_FIELD(AbilityOL,Word168,0x168); OL_FIELD(AbilityOL,Word16C,0x16c);
OL_FIELD(AbilityOL,Sounds,0x170); OL_FIELD(AbilityOL,Enabled1B1,0x1b1); OL_FIELD(AbilityOL,State1B4,0x1b4); OL_FIELD(AbilityOL,Names1C0,0x1c0);
OL_FIELD(AbilityOL,Flag220,0x220); OL_FIELD(AbilityOL,Word224,0x224); OL_FIELD(AbilityOL,Name228,0x228); OL_FIELD(AbilityOL,Flag24C,0x24c);
// 24-byte records moved by 0x1404bad70. Six scalar dword assignments,
// rather than a bulk copy, preserve the original order even on overlap.
struct Record24OL { std::uint32_t Words[6]; };
OL_FIELD(Record24OL,Words,0); static_assert(sizeof(Record24OL)==0x18);
struct RecordArrayOL { void* VTable; Record24OL* Data; std::int32_t Count; std::uint32_t CapacityFlags; };
OL_FIELD(RecordArrayOL,Data,8); OL_FIELD(RecordArrayOL,CapacityFlags,0x14);
}
namespace leaf {
void* Construct_Config_OL(void* object) {
    auto* s=static_cast<ConfigOL*>(object);
    for(auto& x:s->Names0) InitStringOL(x);
    for(auto& x:s->Lists40) { x.First=nullptr; x.Last=nullptr; x.End=nullptr; }
    for(auto& x:s->NamesE8) InitStringOL(x);
    s->List2E8={}; s->List300={}; engine::story::Install_Event_Nested_Vector(&s->Nested,false);
    s->Nested.Vector=nullptr; s->Nested.ActiveCount=0; s->Nested.VectorMax=0; s->Nested.IsAllocated=0;
    InitStringOL(s->Name330); s->Word350=0; for(auto& x:s->Names358) InitStringOL(x);
    s->EnabledA=1; s->EnabledB=1; s->Flag3BA=0; for(auto& x:s->State) x=0;
    InitStringOL(s->Name3D0); s->Flag3F0=0; s->Scalar=-1.0f;
    ClearStringOL(s->Names0[0]); ClearStringOL(s->Names0[1]);
    ClearStringsOL(s->Lists40[0]); ClearStringsOL(s->Lists40[1]); ClearStringsOL(s->Lists40[2]);
    for(auto& x:s->NamesE8) ClearStringOL(x);
    ClearStringsOL(s->List300); ClearStringOL(s->Name330); ClearStringsOL(s->List2E8);
    return object;
}
REIMPL_REPLACE(0x14044fbf0,leaf::Construct_Config_OL);
void* Construct_Special_Ability_Data_OL(void* object) {
    auto* s=static_cast<AbilityOL*>(object);
    engine::abilities::Install_Unit_Table(object);s->Word10=0;unsigned refs=0,sounds=0;
    try{
    Construct_NameRef_Vector_Register_Flag(&s->Names38);refs=1; Clear_Pair16_Base(&s->Pair58);
    InitStringOL(s->Name68); Clear_Pair16_Base(&s->Pair90); Construct_NameRef_Vector_Register_Flag(&s->NamesE8);refs=2;
    s->Names110.First=nullptr; InitStringOL(s->Armor); InitStringOL(s->Damage); s->Names110.Last=nullptr; s->Names110.End=nullptr;
    for(auto& x:s->Sounds){audio::Construct_SFX_Reference(reinterpret_cast<SFXEventReferenceClass*>(&x));++sounds;}
    s->Name228.Pointer=nullptr; for(auto& x:s->Names1C0) InitStringOL(x); s->Name228.Size=0; s->Name228.Capacity=15;
    s->Word18=0; s->Flag1C=0; s->Reference20=0; s->Word28=0; s->Flag2C=0; s->Reference30=0;
    s->OneA0=1; s->WordA8=0; s->MinusOne=-1.0f; s->Enabled10C=1; ClearStringsOL(s->Names110);
    // Both freshly constructed names have SSO capacity 15; the original
    // takes the no-allocation branch of its inlined assign in each case.
    s->Armor.Size=13; std::memmove(s->Armor.Buffer,"Armor_Default",13); s->Armor.Buffer[13]=0;
    s->Word168=0; s->Damage.Size=14; std::memmove(s->Damage.Buffer,"Damage_Default",14); s->Damage.Buffer[14]=0;
    s->Word16C=0; s->State1B4[0]=0; s->State1B4[1]=0; s->Enabled1B1=1; s->Flag220=0;
    for(auto& x:s->Names1C0) ClearStringOL(x);
    s->Word224=0; s->Flag24C=0; for(auto& x:s->Factors) x=1.0f; for(auto& x:s->FlagsE0) x=1;
    }catch(...){while(sounds)audio::Destroy_SFX_Reference(&s->Sounds[--sounds]);if(refs>=2)Remove_From_Global_Vector_Then_Destroy(&s->NamesE8);if(refs>=1)Remove_From_Global_Vector_Then_Destroy(&s->Names38);engine::abilities::Install_Destroyed_Table(object);throw;}
    return object;
}
REIMPL_REPLACE(0x140565010,leaf::Construct_Special_Ability_Data_OL);
std::uintptr_t Move_Records24_OL(void* object,std::int32_t destination,std::int32_t source,std::int32_t count) {
    auto* s=static_cast<RecordArrayOL*>(object); const auto initial=static_cast<std::uintptr_t>(static_cast<std::intptr_t>(destination));
    if(count==0) return initial;
    if(s->CapacityFlags & 0x80000000U) return reinterpret_cast<std::uintptr_t>(std::memmove(s->Data+destination,s->Data+source,static_cast<std::size_t>(static_cast<std::int64_t>(count)*24)));
    const bool backward=source<destination;
    if(count<1) return backward?static_cast<std::uint32_t>(static_cast<std::uint32_t>(source)+static_cast<std::uint32_t>(count)-1U):initial;
    std::int64_t dst=destination,src=source;
    if(backward) { dst=static_cast<std::int32_t>(static_cast<std::uint32_t>(destination)+static_cast<std::uint32_t>(count)-1U); src=static_cast<std::int32_t>(static_cast<std::uint32_t>(source)+static_cast<std::uint32_t>(count)-1U); }
    std::uint32_t result=0;
    for(std::int32_t i=0;i<count;++i) {
        auto* data=s->Data;
        for(unsigned j=0;j<6;++j) { result=data[src].Words[j]; data[dst].Words[j]=result; }
        if(backward) { --dst; --src; } else { ++dst; ++src; }
    }
    return result;
}
REIMPL_REPLACE(0x1404bad70,leaf::Move_Records24_OL);
}

namespace {
float SqrtOL(float x) { return foundation::Square_Root(x); }
double AbsOL(double x) { return foundation::Absolute(x); }
float CosOL(float x) { return foundation::Cosine(x); }
float SinOL(float x) { return foundation::Sine(x); }
float NegateOL(float x) { return std::bit_cast<float>(std::bit_cast<std::uint32_t>(x)^0x80000000U); }
struct CurveOwnerOL { std::uint8_t Unknown[0x16c]; float Total,Initial,Ramp,Cruise,Final; };
OL_FIELD(CurveOwnerOL,Total,0x16c); OL_FIELD(CurveOwnerOL,Initial,0x170); OL_FIELD(CurveOwnerOL,Ramp,0x174); OL_FIELD(CurveOwnerOL,Cruise,0x178); OL_FIELD(CurveOwnerOL,Final,0x17c);
struct CurveTableOL { std::uint8_t Cleared[0x60]; std::uint32_t Count; float Initial[10],Ramp[10],Cruise[75],Final[30]; };
OL_FIELD(CurveTableOL,Cleared,0); OL_FIELD(CurveTableOL,Count,0x60); OL_FIELD(CurveTableOL,Initial,0x64); OL_FIELD(CurveTableOL,Ramp,0x8c); OL_FIELD(CurveTableOL,Cruise,0xb4); OL_FIELD(CurveTableOL,Final,0x1e0);
// Fixed easing arguments in the disassembly are 0, 0.5, 1. The computed
// scale is 2 / ((1 - 0.5) + 1), with every operation single precision.
float EaseOL(float x) {
    const float scale=2.0f/1.5f;
    if(x<0.0f) return ((scale*x)*x)/0.00001f; // .rdata 0x140852504
    float sum=(scale*0.0f)/2.0f;
    if(x<=0.5f) return sum+(x-0.0f)*scale;
    sum=sum+(0.5f-0.0f)*scale;
    return sum+((((x-(x*x)/2.0f)-0.5f)+(0.5f*0.5f)/2.0f)*scale)/0.5f;
}
// Stack key extent 0x60, from rsp+0x20 to the next record at rsp+0x80.
// Insert_Position_Key/Insert_Rotation_Key copy fields through byte +0x52.
struct TrackKeyOL {
    Vec3OL Position; float Tangents[6]; std::uint32_t Frame,Mode;
    std::int32_t DefaultA,DefaultB; std::uint32_t Word34; float Controls[4]; float Value48;
    std::uint32_t Duration; std::uint16_t Flags; std::uint8_t Flag52,Unused53[13];
};
OL_FIELD(TrackKeyOL,Position,0); OL_FIELD(TrackKeyOL,Tangents,0xc); OL_FIELD(TrackKeyOL,Frame,0x24); OL_FIELD(TrackKeyOL,Mode,0x28);
OL_FIELD(TrackKeyOL,DefaultA,0x2c); OL_FIELD(TrackKeyOL,DefaultB,0x30); OL_FIELD(TrackKeyOL,Word34,0x34); OL_FIELD(TrackKeyOL,Controls,0x38);
OL_FIELD(TrackKeyOL,Value48,0x48); OL_FIELD(TrackKeyOL,Duration,0x4c); OL_FIELD(TrackKeyOL,Flags,0x50); OL_FIELD(TrackKeyOL,Flag52,0x52); static_assert(sizeof(TrackKeyOL)==0x60);
void InitKeyOL(TrackKeyOL& k,const Vec3OL& p,std::uint32_t frame,std::uint32_t mode,float control,float value) {
    k.Position=p; for(auto& x:k.Tangents) x=0.0f; k.Frame=frame; k.Mode=mode; k.DefaultA=-1; k.DefaultB=-1;
    k.Word34=0; k.Controls[0]=0.5f; k.Controls[1]=0.0f; k.Controls[2]=0.0f; k.Controls[3]=control;
    k.Value48=value; k.Duration=300; k.Flags=0; k.Flag52=0;
}
struct PathKeyOL { float X,Y,Z,DX,DY,DZ,Speed; std::uint32_t Unknown1C[5]; float Time; };
OL_FIELD(PathKeyOL,X,0); OL_FIELD(PathKeyOL,Y,4); OL_FIELD(PathKeyOL,Z,8); OL_FIELD(PathKeyOL,DX,12); OL_FIELD(PathKeyOL,DY,16); OL_FIELD(PathKeyOL,DZ,20); OL_FIELD(PathKeyOL,Speed,24); OL_FIELD(PathKeyOL,Time,48); static_assert(sizeof(PathKeyOL)==52);
struct PathOL { std::uint8_t Unknown0[0x18]; Vector<PathKeyOL> Keys; std::uint8_t Unknown30[0x30]; std::uint32_t Index; };
OL_FIELD(PathOL,Keys,0x18); OL_FIELD(PathOL,Index,0x60);
struct PathObjectOL { std::uint8_t Unknown0[0x78]; float X,Y; std::uint8_t Unknown80[0x28]; void* Component; };
OL_FIELD(PathObjectOL,X,0x78); OL_FIELD(PathObjectOL,Y,0x7c); OL_FIELD(PathObjectOL,Component,0xa8);
struct BisectorOL { float X,Y,DX,DY; };
OL_FIELD(BisectorOL,X,0); OL_FIELD(BisectorOL,Y,4); OL_FIELD(BisectorOL,DX,8); OL_FIELD(BisectorOL,DY,12); static_assert(sizeof(BisectorOL)==16);
void NormalizeOL(float& x,float& y) { const float len=SqrtOL(x*x+y*y); if(len>0.0f) { const float scale=1.0f/len; x=x*scale; y=y*scale; } }
PathKeyOL* EntryOL(Vector<PathKeyOL>* v,std::uint32_t i) { return static_cast<PathKeyOL*>(leaf::Get_Entry_Clamped(v,i)); }
std::uint32_t CountOL(const Vector<PathKeyOL>& v) { return static_cast<std::uint32_t>((reinterpret_cast<std::intptr_t>(v.Last)-reinterpret_cast<std::intptr_t>(v.First))/52); }
}
namespace leaf {
void Initialize_Motion_Curve_OL(void* object) {
    auto* s=static_cast<CurveOwnerOL*>(object); auto* t=static_cast<CurveTableOL*>(engine::camera::Motion_Curve_Table());
    t->Count=0; for(auto& x:t->Cleared) x=0; for(auto& x:t->Initial) x=750.0f;
    float initial=0.0f; for(int i=0;i<10;++i) initial=initial+750.0f; s->Initial=initial;
    float ramp=0.0f;
    for(int i=1;i<=10;++i) { const float v=750.0f-EaseOL(static_cast<float>(i)/10.0f)*(750.0f-8.125f); t->Ramp[i-1]=v; ramp=ramp+v; }
    s->Ramp=ramp; for(auto& x:t->Cruise) x=8.125f;
    float cruise=0.0f; for(int i=0;i<75;++i) cruise=cruise+8.125f; s->Cruise=cruise;
    float final=0.0f;
    for(int i=1;i<=30;++i) { const float v=8.125f-EaseOL(static_cast<float>(i)/30.0f)*8.125f; t->Final[i-1]=v; final=final+v; }
    s->Final=final; s->Total=((initial+ramp)+cruise)+final;
}
REIMPL_REPLACE(0x14049b680,leaf::Initialize_Motion_Curve_OL);
std::uint32_t Add_Track_Transition_OL(void* track,const float* first,const float* second,const float* target) {
    TrackKeyOL rotation; InitKeyOL(rotation,{0.0f,0.0f,0.0f},0,0,0.0f,0.0f);
    const auto mode=foundation::random_integer((&engine::camera::Random_State()),0,1);
    float x=first[0]-second[0], y=first[1]-second[1], z=first[2]-second[2];
    Vec3OL p;
    if(mode==0) {
        x=x*0.05f; z=z*0.05f; y=y*0.05f;
        p={x+second[0],y+second[1],z+second[2]};
        const float len=SqrtOL((y*y+x*x)+z*z);
        if(len>0.0f) { const float scale=1.0f/len; x=x*scale; y=y*scale; }
        // COMISS/JB treats unordered like the negative branch.
        if(!(x>=0.0f)) y=NegateOL(y); else x=NegateOL(x);
        float dz=0.0f; const float flat=SqrtOL((x*x+y*y)+0.0f);
        if(flat>0.0f) { const float scale=1.0f/flat; y=y*scale; x=x*scale; dz=scale*0.0f; }
        p.X=p.X+y*300.0f; p.Y=x*300.0f+p.Y; p.Z=dz*300.0f+p.Z+70.0f;
    } else if(mode==1) p={x+first[0],y+first[1],first[2]-70.0f};
    else return static_cast<std::uint32_t>(mode);
    TrackKeyOL key; InitKeyOL(key,p,0,2,0.0f,0.0f); Insert_Position_Key(track,&key);
    if(mode==0) rotation.Controls[3]=0.5f;
    InitKeyOL(key,p,35,mode==0?1U:0U,0.5f,0.0f); Insert_Position_Key(track,&key);
    rotation.Value48=0.5f;
    InitKeyOL(key,{target[0],target[1],target[2]},120,mode==0?1U:0U,mode==0?0.5f:0.0f,0.5f); Insert_Position_Key(track,&key);
    rotation.Position={first[0],first[1],first[2]}; rotation.Mode=2; Insert_Rotation_Key(track,&rotation);
    rotation.Position={first[0],first[1],first[2]}; rotation.Frame=23; rotation.DefaultA=-1; rotation.Mode=1; Insert_Rotation_Key(track,&rotation);
    rotation.Position={second[0],second[1],second[2]}; rotation.Frame=120; rotation.DefaultA=-1; rotation.Mode=1; return Insert_Rotation_Key(track,&rotation);
}
REIMPL_REPLACE(0x14049e570,leaf::Add_Track_Transition_OL);
bool Signed_Path_Separation_OL(void*,void* first,void* second,float* distance) {
    auto* a=static_cast<PathObjectOL*>(first); auto* b=static_cast<PathObjectOL*>(second); *distance=0.0f;
    if(!a->Component || !b->Component) return false;
    auto* pa=static_cast<PathOL*>(collision::Collision_Last_Ticket(a->Component));
    auto* pb=static_cast<PathOL*>(collision::Collision_Last_Ticket(b->Component)); if(!pa || !pb) return false;
    float ax=a->X,ay=a->Y,bx=b->X,by=b->Y; std::uint32_t ia=pa->Index,ib=pb->Index;
    auto advance=[&](PathOL* path,std::uint32_t& index,std::uint32_t limit,float& x,float& y,bool subtract) {
        while(index<limit) {
            // rsp+0x48 to rsp+0x60 is a 24-byte output local.
            struct BisectorLocal { BisectorOL Line; std::uint8_t Unused[8]; } result;
            auto& line=result.Line; Path_Bisector_OF(path,&line.X,index); float delta[4];
            if(!Get_Path_Segment_Delta(path,index,delta)) break;
            float dx=delta[0],dy=delta[1]; NormalizeOL(dx,dy);
            const float nx=NegateOL(line.DY),ny=line.DX;
            if(static_cast<float>(AbsOL(static_cast<double>(ny*dy+dx*nx)))==1.0f) break;
            const float cross=dx*ny-dy*nx; if(cross==0.0f) break;
            const float t=((line.X-x)*dy-(line.Y-y)*dx)/cross;
            const float newY=line.Y+ny*t,newX=line.X+nx*t;
            const float vx=x-newX,vy=y-newY;
            const float length=subtract?SqrtOL(vy*vy+vx*vx):SqrtOL(vx*vx+vy*vy);
            if(subtract) *distance=*distance-length; else *distance=length+*distance;
            ++index; x=newX; y=newY;
        }
    };
    advance(pa,ia,ib,ax,ay,false); advance(pb,ib,ia,bx,by,true);
    if(ia!=ib) return false;
    float delta[4]; if(!Get_Path_Segment_Delta(pa,ia,delta)) return false;
    auto* point=EntryOL(&pa->Keys,ia); const float py=point->Y,px=point->X;
    float normal[2]={delta[0],delta[1]}; Normalize_Vec2_Fast_Entry(normal);
    *distance=((normal[1]*(by-py)+normal[0]*(bx-px))-(normal[1]*(ay-py)+normal[0]*(ax-px)))+*distance;
    return true;
}
REIMPL_REPLACE(0x140412bf0,leaf::Signed_Path_Separation_OL);
float Remaining_Path_Projection_OL(void* object,const float* position) {
    auto* s=static_cast<PathOL*>(object); std::uint32_t i=s->Index,next=i+1; float x=position[0],y=position[1],total=0.0f;
    while(next<CountOL(s->Keys)) {
        BisectorOL line; Path_Bisector_OF(s,&line.X,i);
        const float dot=line.DX*(x-line.X)+line.DY*(y-line.Y); if(dot<0.0f) total=total-dot;
        auto* point=EntryOL(&s->Keys,i); x=point->X; y=point->Y;
        if(next<CountOL(s->Keys)) {
            auto* a=EntryOL(&s->Keys,i); auto* b=EntryOL(&s->Keys,next);
            float dy=b->Y-a->Y,dx=b->X-a->X; NormalizeOL(dx,dy); NormalizeOL(dx,dy);
            const float nx=NegateOL(line.DY);
            if(static_cast<float>(AbsOL(static_cast<double>(line.DX*dy+dx*nx)))!=1.0f) {
                const float cross=line.DX*dx-dy*nx;
                if(cross!=0.0f) { const float t=((line.X-x)*dy-(line.Y-y)*dx)/cross; y=line.Y+line.DX*t; x=line.X+t*nx; }
            }
        }
        ++i; ++next;
    }
    return total;
}
REIMPL_REPLACE(0x1405c5530,leaf::Remaining_Path_Projection_OL);
}

namespace {
struct SpeedProfileOL { std::uint8_t Unknown0[0x198]; float Angle; std::uint8_t Unknown19C[0x50]; float Acceleration,Deceleration; };
OL_FIELD(SpeedProfileOL,Angle,0x198); OL_FIELD(SpeedProfileOL,Acceleration,0x1ec); OL_FIELD(SpeedProfileOL,Deceleration,0x1f0);
PathKeyOL* SampleOL(void* vector,std::uint32_t index) { return reinterpret_cast<PathKeyOL*>(reinterpret_cast<LocomotorSubObject*>(vector)->Key_Or_Default(static_cast<std::uint32_t>(index))); }
float Distance3OL(const Vec3OL& a,const Vec3OL& b) {
    const float y=a.Y-b.Y,x=a.X-b.X,z=a.Z-b.Z; return SqrtOL((y*y+x*x)+z*z);
}
struct GridObjectOL { std::uint8_t Unknown0[0x8c]; float Angle; std::uint8_t Unknown90[0x208]; void* Type; };
OL_FIELD(GridObjectOL,Angle,0x8c); OL_FIELD(GridObjectOL,Type,0x298);
struct GridRequestOL {
    std::uint8_t Unknown0[0x108]; float StartX,StartY,Unknown110,EndX,EndY; std::uint8_t Unknown11C[4]; GridObjectOL* Object;
    std::uint8_t Unknown128[0x28]; std::int32_t StartCell[2],EndCell[2];
};
OL_FIELD(GridRequestOL,StartX,0x108); OL_FIELD(GridRequestOL,StartY,0x10c); OL_FIELD(GridRequestOL,EndX,0x114); OL_FIELD(GridRequestOL,EndY,0x118);
OL_FIELD(GridRequestOL,Object,0x120); OL_FIELD(GridRequestOL,StartCell,0x150); OL_FIELD(GridRequestOL,EndCell,0x158);
struct GridGlobalsOL { std::int32_t Width,Height; float CellX,CellY,OffsetX,OffsetY; };
OL_FIELD(GridGlobalsOL,Width,0); OL_FIELD(GridGlobalsOL,Height,4); OL_FIELD(GridGlobalsOL,CellX,8); OL_FIELD(GridGlobalsOL,CellY,12); OL_FIELD(GridGlobalsOL,OffsetX,16); OL_FIELD(GridGlobalsOL,OffsetY,20);
float MinSSEOL(float a,float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a),_mm_set_ss(b))); }
float MaxSSEOL(float a,float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a),_mm_set_ss(b))); }
std::int32_t Trunc32OL(float f) { return _mm_cvtt_ss2si(_mm_set_ss(f)); }
std::int64_t Trunc64OL(float f) { return _mm_cvttss_si64(_mm_set_ss(f)); }
template<class T> struct MatrixOL { std::uint32_t Columns,Rows; T* Data; };
OL_FIELD(MatrixOL<double>,Columns,0); OL_FIELD(MatrixOL<double>,Rows,4); OL_FIELD(MatrixOL<double>,Data,8);
OL_FIELD(MatrixOL<std::uint32_t>,Columns,0); OL_FIELD(MatrixOL<std::uint32_t>,Rows,4); OL_FIELD(MatrixOL<std::uint32_t>,Data,8);
}
namespace leaf {
void Insert_Speed_Transition_Keys_OL(void* object,void* keys) {
    auto* s=static_cast<SpeedProfileOL*>(object); auto* v=static_cast<Vector<PathKeyOL>*>(keys);
    const float acceleration=s->Acceleration,deceleration=s->Deceleration;
    std::uint32_t i=0,next=1;
    while(next<CountOL(*v)) {
        auto* a=SampleOL(keys,i); auto* b=SampleOL(keys,next);
        const float firstSpeed=a->Speed;
        if(0.0001f>firstSpeed-b->Speed && 0.0001f>b->Speed-firstSpeed) { ++i; ++next; continue; }
        const float secondSpeed=b->Speed,delta=secondSpeed-firstSpeed;
        const float radians=((3.1415927410125732f*2.0f)/360.0f)*s->Angle;
        const float cosine=(std::bit_cast<std::uint32_t>(radians)&0x7f800000U)>0x1d000000U?CosOL(radians):1.0f;
        const float dot=(a->DY*b->DY+a->DX*b->DX)+a->DZ*b->DZ;
        if(cosine>dot) { ++i; ++next; continue; }
        const Vec3OL ap={a->X,a->Y,a->Z},bp={b->X,b->Y,b->Z};
        const float separation=Distance3OL(ap,bp); const float rate=delta<0.0f?deceleration:acceleration;
        const float span=std::bit_cast<float>(std::bit_cast<std::uint32_t>(secondSpeed*secondSpeed-firstSpeed*firstSpeed)&0x7fffffffU)/(rate*2.0f);
        if(span+s->Acceleration>=separation) { ++i; ++next; continue; }
        // COMISS/JB also takes the insertion path when the threshold is NaN.
        const bool slowing=delta<0.0f;
        Vec3OL direction=slowing?Vec3OL{a->X-b->X,a->Y-b->Y,a->Z-b->Z}:Vec3OL{b->X-a->X,b->Y-a->Y,b->Z-a->Z};
        const float len=SqrtOL((direction.Y*direction.Y+direction.X*direction.X)+direction.Z*direction.Z);
        if(len>0.0f) { const float scale=1.0f/len; direction.X=direction.X*scale; direction.Y=scale*direction.Y; direction.Z=scale*direction.Z; }
        const float dx=a->DX,dz=a->DZ,speed=slowing?a->Speed:b->Speed,dy=a->DY;
        // Each position local occupies 16 bytes in the original frame.
        struct PositionLocal { Vec3OL Position; std::uint32_t Unused; } point;
        const Vec3OL origin=slowing?bp:ap;
        point.Position={direction.X*span+origin.X,direction.Y*span+origin.Y,direction.Z*span+origin.Z};
        const float remaining=Distance3OL(point.Position,slowing?ap:bp);
        const float time=slowing?remaining/speed+a->Time:b->Time-remaining/speed;
        static_cast<LocomotorSubObject*>(keys)->Insert_Position(&point.Position.X,next);
        auto* added=SampleOL(keys,next); i+=2; next+=2;
        added->Time=time; added->Speed=speed; added->DZ=dz; added->DY=dy; added->DX=dx;
    }
}
REIMPL_REPLACE(0x14059e080,leaf::Insert_Speed_Transition_Keys_OL);
std::uint64_t Compute_Grid_Endpoints_OL(void* object) {
    auto* s=static_cast<GridRequestOL*>(object); auto* g=reinterpret_cast<GridGlobalsOL*>(&engine::modes::Terrain_Grid());
    const float objectScale=s->Object?Scaled_Field_38C_By_Mode(s->Object->Type):-1.0f;
    if(s->Object && objectScale>=0.0f) {
        s->StartCell[0]=Trunc32OL((g->OffsetX+s->StartX)/g->CellX); s->StartCell[1]=Trunc32OL((g->OffsetY+s->StartY)/g->CellY);
    } else {
        const float cell=g->CellX;
        const float rawX=((s->StartX-(1.0f/2.0f)*cell)+cell/2.0f)/cell;
        const float rawY=((s->StartY-(1.0f/2.0f)*cell)+cell/2.0f)/cell;
        const float y=MinSSEOL(static_cast<float>(g->Height)+0.0f,MaxSSEOL(0.0f,rawY));
        const float x=MinSSEOL(static_cast<float>(g->Width)+0.0f,MaxSSEOL(0.0f,rawX));
        const auto floorX=static_cast<std::uint32_t>(Trunc64OL(x)); const auto ceilX=static_cast<std::uint32_t>(Trunc64OL(x+0.9999989867210388f));
        const auto floorY=static_cast<std::uint32_t>(Trunc64OL(y)); const auto ceilY=static_cast<std::uint32_t>(Trunc64OL(y+0.9999989867210388f));
        const float left=static_cast<float>(static_cast<std::uint64_t>(floorX))-x;
        const float right=1.0f-static_cast<float>(AbsOL(static_cast<double>(left)));
        const float bottom=static_cast<float>(static_cast<std::uint64_t>(floorY))-y;
        const float top=1.0f-static_cast<float>(AbsOL(static_cast<double>(bottom)));
        float facingX=0.0f,facingY=0.0f;
        if(s->Object) {
            const float angle=((3.1415927410125732f*2.0f)/360.0f)*s->Object->Angle;
            const bool tiny=(std::bit_cast<std::uint32_t>(angle)&0x7f800000U)<=0x1d000000U;
            facingY=tiny?angle:SinOL(angle); facingX=tiny?1.0f:CosOL(angle);
            const double len=static_cast<double>(SqrtOL(facingX*facingX+facingY*facingY));
            if(len!=0.0) { facingX=static_cast<float>(static_cast<double>(facingX)/len); facingY=static_cast<float>(static_cast<double>(facingY)/len); }
        }
        float score=3.0f,chosenX=0.0f,chosenY=0.0f;
        if(floorY<=ceilY) {
            std::uint32_t row=floorY;
            do {
                if(floorX<=ceilX) {
                    std::uint32_t col=floorX;
                    do {
                        const float vx=col==floorX?left:right;
                        const float vy=row==floorY?bottom:(row==ceilY?top:0.0f);
                        if(vy*vy+vx*vx==0.0f) { chosenX=vx; chosenY=vy; break; }
                        float nx=vx,ny=vy; const double len=static_cast<double>(SqrtOL(vy*vy+vx*vx));
                        if(len!=0.0) { nx=static_cast<float>(static_cast<double>(vx)/len); ny=static_cast<float>(static_cast<double>(vy)/len); }
                        const float candidate=1.0f-(facingX*nx+facingY*ny);
                        if(score>candidate) { score=candidate; chosenX=vx; chosenY=vy; }
                        ++col;
                    } while(col<=ceilX);
                }
                ++row;
            } while(row<=ceilY);
        }
        s->StartCell[0]=Trunc32OL(chosenX+x); s->StartCell[1]=Trunc32OL(chosenY+y);
    }
    s->EndCell[0]=Trunc32OL((g->OffsetX+s->EndX)/g->CellX); s->EndCell[1]=Trunc32OL((g->OffsetY+s->EndY)/g->CellY);
    return static_cast<std::uint32_t>(s->EndCell[0])|(static_cast<std::uint64_t>(static_cast<std::uint32_t>(s->EndCell[1]))<<32);
}
REIMPL_REPLACE(0x1405a1910,leaf::Compute_Grid_Endpoints_OL);
bool Compute_All_Pairs_Paths_OL(void* source,void* distances,void* nextHops) {
    auto* a=static_cast<MatrixOL<double>*>(source); auto* d=static_cast<MatrixOL<double>*>(distances); auto* h=static_cast<MatrixOL<std::uint32_t>*>(nextHops);
    const auto n=a->Columns,rows=a->Rows;
    if(n!=rows || n!=d->Columns || n!=h->Columns || rows!=d->Rows || rows!=h->Rows) return false;
    const std::uint32_t count=rows*n;
    // The allocation branch in the original is unreachable: the dimensions
    // have just been checked equal and neither object has been modified.
    auto* data=a->Data;
    for(std::uint64_t i=0;i<count;++i) d->Data[i]=data[i];
    static thread_local engine::ai::Travel_Path_Cache paths;
    paths.Resolve(d->Data,h->Data,n);
    return true;
}
REIMPL_REPLACE(0x140662140,leaf::Compute_All_Pairs_Paths_OL);
}
