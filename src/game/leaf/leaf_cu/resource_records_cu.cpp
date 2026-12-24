#include "game/lua/script/signal_wrapper_cache.hpp"
#include "game/lua/script/script_proxy.hpp"
#include "game/lua/script/member_map.hpp"
#include "game/lua/script/thread_value.hpp"
#include "game/render/terrain_queries.hpp"
#include "leaf_api_cu.hpp"
#include "core/hook.hpp"
#include "game/statics/static_templates.hpp"
#include <bit>
#include <cstddef>
#include <cstdint>
#include <xmmintrin.h>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_ri/leaf_api_ri.hpp"
#include "game/leaf/leaf_ss/leaf_api_ss.hpp"
#include "game/leaf/leaf_sr/leaf_api_sr.hpp"
namespace {
struct PairNode { PairNode* Next; PairNode* Previous; std::uint64_t First,Second; void* Object; };
struct PairBucket { PairNode* First;PairNode* Last; };
struct PairTable { std::uint8_t Gap0[8];PairNode* Head;std::uint64_t Count;PairBucket* Buckets;std::uint8_t Gap20[16];std::uint64_t Mask; };
static_assert(sizeof(PairNode)==0x28 && offsetof(PairTable,Buckets)==0x18 && offsetof(PairTable,Mask)==0x30);
struct ResourceToken { std::uint8_t Gap0[0x38];std::uint64_t First,Second; };
struct AlternateResourceToken { std::uint8_t Gap0[0x40];std::uint64_t First,Second; };
static_assert(offsetof(ResourceToken,First)==0x38 && offsetof(AlternateResourceToken,Second)==0x48);
std::uint64_t PairHash(std::uint64_t first,std::uint64_t second) { return (first^0xdeadbeefULL)+(second^0xdeadbeefULL); }
struct StringRecord64 { void* Reference;std::uint64_t Unknown8;std::uint64_t StringStorage[2];std::uint64_t Length,Capacity;std::uint32_t Value;std::uint8_t Flag,Padding[3];std::uint64_t Tail; };
static_assert(sizeof(StringRecord64)==64 && offsetof(StringRecord64,Capacity)==0x28 && offsetof(StringRecord64,Tail)==0x38);
struct HashRecord64 { std::uint8_t Data[64]; };
template<class T> struct VectorStorage { T* Begin;T* End;T* Capacity; };
std::uint64_t Count64(const void* end,const void* begin) { return std::uint64_t(std::bit_cast<std::int64_t>(reinterpret_cast<std::uintptr_t>(end)-reinterpret_cast<std::uintptr_t>(begin))>>6); }
struct CountedValue {std::uint8_t Gap0[0x10];std::int32_t Count;};
struct CounterNode { CounterNode* Next;CounterNode* Previous;std::uint64_t Key;CountedValue* Value;};
struct CounterBucket {CounterNode* First;CounterNode* Last;};
struct CounterTable {std::uint8_t Gap0[0x50];CounterNode* Head;std::uint8_t Gap58[8];CounterBucket* Buckets;std::uint8_t Gap68[16];std::uint64_t Mask;};
static_assert(offsetof(CounterTable,Buckets)==0x60 && offsetof(CounterTable,Mask)==0x78);
__declspec(noinline) float Mul(float a,float b) {return _mm_cvtss_f32(_mm_mul_ss(_mm_set_ss(a),_mm_set_ss(b)));}
__declspec(noinline) float Add(float a,float b) {return _mm_cvtss_f32(_mm_add_ss(_mm_set_ss(a),_mm_set_ss(b)));}
__declspec(noinline) float Sub(float a,float b) {return _mm_cvtss_f32(_mm_sub_ss(_mm_set_ss(a),_mm_set_ss(b)));}
struct Ray {float Origin[3];float Gap[3];float Direction[3];};
struct Plane {float Normal[3];float Distance;};
struct Hit {std::uint8_t WantPoint;std::uint8_t Gap1[3];float Distance;std::uint8_t Gap8[4];float Normal[3];float Point[3];};
static_assert(offsetof(Ray,Direction)==0x18 && offsetof(Hit,Normal)==0xc && offsetof(Hit,Point)==0x18);
}
namespace leaf {
// Global buckets and object identity are both checked before unregistering a token.
void Remove_Resource_Token_CU(void* self) {engine::lua::Remove_Script_Proxy_Token(self);}
REIMPL_REPLACE(0x1402589e0,Remove_Resource_Token_CU);
void Remove_Alternate_Resource_Token_CU(void* self) {engine::lua::Remove_Signal_Wrapper_Token(self);}
REIMPL_REPLACE(0x1402599e0,Remove_Alternate_Resource_Token_CU);
void Resize_Reference_String_Records_CU(void* self,std::uint64_t size) {
    auto* vector=static_cast<VectorStorage<StringRecord64>*>(self);auto* end=vector->End;auto* begin=vector->Begin;const auto count=Count64(end,begin);
    if(size<count) {
        auto* newEnd=begin+size;
        for(auto* cursor=newEnd;cursor!=end;++cursor) leaf::Destroy_Lua_Record_RI(cursor);
        vector->End=newEnd;return;
    }
    if(size==count) return;
    if(Count64(vector->Capacity,begin)<size) {leaf::Resize_ScriptRecord64_Reallocate_SS(self,size);return;}
    for(auto remaining=size-count;remaining;--remaining,++end) {
        end->Reference=nullptr;end->Unknown8=0;end->StringStorage[0]=0;
        end->Length=0;end->Capacity=15;end->Value=0;end->Flag=0;end->Tail=0;
    }
    vector->End=end;
}
REIMPL_REPLACE(0x1402490c0,Resize_Reference_String_Records_CU);
void Resize_Hash_Records_CU(void* self,std::uint64_t size) {
    auto* vector=static_cast<VectorStorage<HashRecord64>*>(self);auto* end=vector->End;auto* begin=vector->Begin;const auto count=Count64(end,begin);
    if(size<count) {
        auto* newEnd=begin+size;
        for(auto* cursor=newEnd;cursor!=end;++cursor) engine::lua::Tidy_Member_Map(cursor);
        vector->End=newEnd;return;
    }
    if(size==count) return;
    if(Count64(vector->Capacity,begin)<size) {leaf::Grow_Lua_Map_Vector_SR(self,size);return;}
    end=static_cast<HashRecord64*>(engine::lua::Construct_Thread_Maps(end,size-count));
    vector->End=end;
}
REIMPL_REPLACE(0x140257710,Resize_Hash_Records_CU);

// Keep scalar arithmetic operand order and all three point values before Z/Y/X stores.
bool Update_Nearest_Ray_Plane_Hit_CU(const void* rayData,const void* planeData,void* hitData) { return engine::graphics::Query_Ray_Plane(rayData,planeData,hitData); }
}
