#include "game/modes/terrain_grid.hpp"
#include "game/leaf/leaf_o/leaf_api_o.hpp"
#include "game/ai/selection_cache.hpp"
#include "game/foundation/trivial_tree28.hpp"
#include "game/config/production.hpp"
#include "game/foundation/math_runtime.hpp"
// Recovery group mv. Original names unknown; layouts follow the assigned disassembly.
#include "game/players/registry_access.hpp"
#include "leaf_api_mv.hpp"
#include "core/hook.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/chunk/chunk_writer.hpp"
#include "game/leaf/leaf_ku/leaf_api_ku.hpp"
#include "game/leaf/leaf_ky/leaf_api_ky.hpp"
#include "game/leaf/leaf_ko/leaf_api_ko.hpp"
#include "game/leaf/leaf_kv/leaf_api_kv.hpp"
#include "game/leaf/leaf_ls/leaf_api_ls.hpp"
#include "game/leaf/leaf_lh/leaf_api_lh.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_kx/leaf_api_kx.hpp"
#include "game/leaf/leaf_md/leaf_api_md.hpp"
#include "game/leaf/leaf_mc/leaf_api_mc.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_bp/leaf_api_bp.hpp"
#include "game/leaf/leaf_g/leaf_api_g.hpp"
#include "game/leaf/leaf_k/leaf_api_k.hpp"
#include "game/leaf/leaf_la/leaf_api_la.hpp"
#include "game/leaf/leaf_kt/leaf_api_kt.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/collision/collision_common.hpp"
#include "game/io/dynamic_vector.hpp"
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <intrin.h>

namespace {
// MSVC hash list, bucket vector, and load-factor policy (all five insertion routines).
struct IntByte { std::uint32_t Key; std::uint8_t Value; std::uint8_t Pad[3]; };
struct IntDouble { std::uint32_t Key; std::uint32_t Pad; double Value; };
struct StringInt { game_stl::String Key; std::int32_t Value; std::uint32_t Pad; };
template<class T> struct HashNode { HashNode* Next; HashNode* Prev; T Value; };
template<class T> struct Bucket { HashNode<T>* First; HashNode<T>* Last; };
template<class T> struct HashTable {
    std::uint32_t Policy; float MaxLoad; HashNode<T>* Head; std::uint64_t Size;
    game_stl::Vector<Bucket<T>> Buckets; std::uint64_t Mask; std::uint64_t Count;
};
struct InsertResult { void* Node; std::uint8_t Inserted; };
static_assert(offsetof(IntByte, Key)==0 && offsetof(IntByte, Value)==4);
static_assert(offsetof(IntDouble, Key)==0 && offsetof(IntDouble, Value)==8);
static_assert(offsetof(StringInt, Key)==0 && offsetof(StringInt, Value)==0x20);
static_assert(sizeof(HashNode<IntByte>)==0x18 && sizeof(HashNode<IntDouble>)==0x20);
static_assert(sizeof(HashNode<StringInt>)==0x38);
static_assert(offsetof(HashNode<IntByte>, Next)==0 && offsetof(HashNode<IntByte>, Prev)==8 && offsetof(HashNode<IntByte>, Value)==0x10);
static_assert(offsetof(HashNode<IntDouble>, Value)==0x10 && offsetof(HashNode<StringInt>, Value)==0x10);
static_assert(offsetof(Bucket<IntByte>, First)==0 && offsetof(Bucket<IntByte>, Last)==8);
static_assert(offsetof(HashTable<IntByte>, MaxLoad)==4 && offsetof(HashTable<IntByte>, Head)==8);
static_assert(offsetof(HashTable<IntByte>, Size)==0x10 && offsetof(HashTable<IntByte>, Buckets)==0x18);
static_assert(offsetof(HashTable<IntByte>, Mask)==0x30 && offsetof(HashTable<IntByte>, Count)==0x38);
static_assert(offsetof(InsertResult, Node)==0 && offsetof(InsertResult, Inserted)==8);

float Unsigned_Float(std::uint64_t n) {
    if (n < (std::uint64_t{1}<<63)) return static_cast<float>(static_cast<std::int64_t>(n));
    const float half=static_cast<float>(static_cast<std::int64_t>((n>>1)|(n&1)));
    return half+half;
}
std::uint64_t Integer_Hash(std::uint32_t key) {
    const std::uint32_t n=(key^0xdeadbeefU)&0x7fffffffU;
    const std::int32_t reduced=static_cast<std::int32_t>((n%127773)*16807-(n/127773)*2836);
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(reduced<0 ? reduced+0x7fffffff : reduced));
}
[[noreturn]] void Hash_Length_Error() {
    reimpl::call<void>(0x1407408dc,reimpl::at<const char>(0x140800768));
    __assume(0);
}
template<class T> void Link_Node(HashTable<T>* map, HashNode<T>* node, HashNode<T>* before, std::uint64_t hash) {
    auto* prev=before->Prev;
    ++map->Size;
    node->Next=before; node->Prev=prev; prev->Next=node; before->Prev=node;
    auto& bucket=map->Buckets.First[hash&map->Mask];
    if (bucket.First==map->Head) { bucket.First=node; bucket.Last=node; }
    else if (bucket.First==before) bucket.First=node;
    else if (bucket.Last==prev) bucket.Last=node;
}
template<bool Signed, class T> bool Key_Less(std::uint32_t a, T b) {
    if constexpr(Signed) return static_cast<std::int32_t>(a)<static_cast<std::int32_t>(b);
    else return a<static_cast<std::uint32_t>(b);
}
template<bool Signed, class T> HashNode<T>* Find_Position(HashTable<T>* map, std::uint32_t key, std::uint64_t hash, HashNode<T>** found) {
    auto& bucket=map->Buckets.First[hash&map->Mask];
    auto* node=bucket.Last; *found=nullptr;
    if (node==map->Head) return map->Head;
    while(Key_Less<Signed>(key,node->Value.Key)) {
        if(node==bucket.First) return node;
        node=node->Prev;
    }
    if(!Key_Less<Signed>(node->Value.Key,key)) *found=node;
    return node->Next;
}
template<bool Signed, bool Zero, bool Whole, class T> void* Insert_Integer(void* self, void* result, const void* source, std::uintptr_t rehash) {
    auto* map=static_cast<HashTable<T>*>(self); auto* out=static_cast<InsertResult*>(result);
    const auto* value=static_cast<const IntByte*>(source);
    const auto hash=Integer_Hash(value->Key);
    HashNode<T>* found;
    auto* before=Find_Position<Signed>(map,value->Key,hash,&found);
    if(found) { out->Node=found; out->Inserted=0; return result; }
    constexpr std::uint64_t limit=sizeof(HashNode<T>)==0x20 ? 0x7ffffffffffffffULL : 0xaaaaaaaaaaaaaaaULL;
    if(map->Size==limit) Hash_Length_Error();
    auto* node=static_cast<HashNode<T>*>(game_stl::Game_New(sizeof(HashNode<T>)));
    if constexpr(Whole) std::memcpy(&node->Value,source,8);
    else {
        node->Value.Key=value->Key;
        if constexpr(sizeof(T)==sizeof(IntDouble)) {
            float input; std::memcpy(&input,&value->Value,4); node->Value.Value=static_cast<double>(input);
        } else node->Value.Value=Zero ? 0 : value->Value;
    }
    const std::uint64_t next=map->Size+1;
    if(Unsigned_Float(next)/Unsigned_Float(map->Count)>map->MaxLoad) {
        const auto count=leaf::Bucket_Count_For_Size_JL(map,next);
        if(rehash==0x140048860) leaf::Rehash_Integer_Table_KU(map,count);
        else leaf::Rehash_Dword_Map_KY(map,count);
        before=Find_Position<Signed>(map,node->Value.Key,hash,&found);
    }
    Link_Node(map,node,before,hash);
    out->Node=node; out->Inserted=1; return result;
}

// MSVC tree nodes, with unsigned key at +0x20 or signed key at +0x1c.
struct TreeNode {
    TreeNode* Left; TreeNode* Parent; TreeNode* Right; std::uint8_t Color; std::uint8_t IsNil;
    std::uint8_t Pad[2]; std::int32_t SignedKey; std::uint32_t UnsignedKey;
};
struct Tree { TreeNode* Head; std::uint64_t Size; };
static_assert(offsetof(TreeNode, Left)==0 && offsetof(TreeNode, Parent)==8 && offsetof(TreeNode, Right)==0x10);
static_assert(offsetof(TreeNode, IsNil)==0x19 && offsetof(TreeNode, SignedKey)==0x1c && offsetof(TreeNode, UnsignedKey)==0x20);
static_assert(offsetof(Tree, Head)==0 && offsetof(Tree, Size)==8);
TreeNode* Successor(TreeNode* node) {
    if(!node->Right->IsNil) { node=node->Right; while(!node->Left->IsNil) node=node->Left; return node; }
    auto* parent=node->Parent;
    while(!parent->IsNil && node==parent->Right) { node=parent; parent=parent->Parent; }
    return parent;
}
template<bool Signed> std::uint64_t Erase_Key(void* self, const void* key) {
    auto* tree=static_cast<Tree*>(self); auto* head=tree->Head;
    auto less=[&](TreeNode* n) { if constexpr(Signed) return n->SignedKey<*static_cast<const std::int32_t*>(key); else return n->UnsignedKey<*static_cast<const std::uint32_t*>(key); };
    auto greater=[&](TreeNode* n) { if constexpr(Signed) return *static_cast<const std::int32_t*>(key)<n->SignedKey; else return *static_cast<const std::uint32_t*>(key)<n->UnsignedKey; };
    auto* first=head; auto* last=head; auto* root=head->Parent; auto* n=root;
    while(!n->IsNil) {
        if(less(n)) n=n->Right;
        else { if(last->IsNil && greater(n)) last=n; first=n; n=n->Left; }
    }
    n=last->IsNil ? root : last->Left;
    while(!n->IsNil) { if(greater(n)) { last=n; n=n->Left; } else n=n->Right; }
    std::uint64_t count=0;
    for(n=first;n!=last;n=Successor(n)) ++count;
    if(first==head->Left && last->IsNil) {
        if constexpr(!Signed) reimpl::original<void(*)(void*)>(0x14008cac0)(self);
        else {
            for(n=head->Parent;!n->IsNil;) {
                foundation::Erase_Trivial_Tree28(self,self,n->Right);
                auto* left=n->Left; game_stl::Game_Delete(n,0x28); n=left;
            }
            head->Parent=head; head->Left=head; head->Right=head; tree->Size=0;
        }
    } else while(first!=last) {
        auto* next=Successor(first);
        // Extract takes the original node, not the successor walked above.
        game_stl::Game_Delete(leaf::Extract_Tree_Node_LH(self,first),Signed ? 0x28 : 0x30);
        first=next;
    }
    return count;
}

// Composite key hash node: numeric discriminator and MSVC string.
struct CompositeKey { std::uint64_t Number; game_stl::String Text; };
static_assert(offsetof(CompositeKey, Number)==0 && offsetof(CompositeKey, Text)==8);
static_assert(offsetof(HashNode<CompositeKey>, Value)==0x10);
template<class T> void Splice(HashNode<T>* node, HashNode<T>* next, HashNode<T>* before) {
    auto* previous=node->Prev; previous->Next=next;
    auto* last=next->Prev; last->Next=before;
    auto* before_previous=before->Prev; before_previous->Next=node;
    before->Prev=last; next->Prev=previous; node->Prev=before_previous;
}

// Eleven adjacent 0x20-byte timed-record maps, as passed to 0x140286360.
struct TimedMap { std::uint8_t Storage[0x20]; };
struct TimedMaps { TimedMap Maps[11]; };
static_assert(sizeof(TimedMap)==0x20 && offsetof(TimedMaps, Maps)==0);
// Spatial collection save fields (0x1405d83e0).
struct SpatialCollection {
    game_stl::Vector<void*> Objects; std::uint32_t Value18; std::uint32_t Value1c;
    std::uint32_t Value20; std::uint8_t Flag24; std::uint8_t Pad25[3];
    std::uint32_t Value28; std::uint32_t Value2c; std::uint8_t Flag30; std::uint8_t Flag31;
};
static_assert(offsetof(SpatialCollection, Objects)==0 && offsetof(SpatialCollection, Value18)==0x18);
static_assert(offsetof(SpatialCollection, Value1c)==0x1c && offsetof(SpatialCollection, Value20)==0x20);
static_assert(offsetof(SpatialCollection, Flag24)==0x24 && offsetof(SpatialCollection, Value28)==0x28);
static_assert(offsetof(SpatialCollection, Value2c)==0x2c && offsetof(SpatialCollection, Flag30)==0x30 && offsetof(SpatialCollection, Flag31)==0x31);

struct Point { std::int32_t X; std::int32_t Y; };
struct PathPolicy { std::uint8_t Pad[0x140]; float Clearance; std::uint8_t Pad144[4]; std::uint8_t Threat; };
static_assert(offsetof(Point, X)==0 && offsetof(Point, Y)==4);
static_assert(offsetof(PathPolicy, Clearance)==0x140 && offsetof(PathPolicy, Threat)==0x148);
struct Triple { float X,Y,Z; };
static_assert(sizeof(Triple)==12 && offsetof(Triple, X)==0 && offsetof(Triple,Y)==4 && offsetof(Triple,Z)==8);
Triple World(Point p) { return {static_cast<float>(p.X)* engine::modes::Terrain_Grid().Cell_Width,static_cast<float>(p.Y)* engine::modes::Terrain_Grid().Cell_Height,0.0f}; }
void Clamp(void* self,Point* out,const Point* point,const void* a,const void* b) {
    reimpl::original<void*(*)(void*,void*,const void*,const void*,const void*)>(0x1405a4040)(self,out,point,a,b);
}
float Clearance(void* self,Triple* a,Triple* b) { return leaf::Sample_Minimum_Path_Clearance_CM(self,&a->X,&b->X); }
} // namespace

namespace leaf {
void* Insert_Signed_Byte_MV(void* self,void* result,const void* value) { return Insert_Integer<true,false,false,IntByte>(self,result,value,0x140048860); }
REIMPL_REPLACE(0x14040c530,leaf::Insert_Signed_Byte_MV);
void Insert_Signed_Byte_Range_MV(void* self,void* begin,void* end) {
    for(auto* n=static_cast<HashNode<IntByte>*>(begin);n!=end;n=n->Next) {
        InsertResult result; Insert_Integer<true,false,true,IntByte>(self,&result,&n->Value,0x140048860);
    }
}
REIMPL_REPLACE(0x14040ccb0,leaf::Insert_Signed_Byte_Range_MV);
void* Insert_Unsigned_Byte_MV(void* self,void* result,const void* value) { return Insert_Integer<false,false,false,IntByte>(self,result,value,0x1402d3220); }
REIMPL_REPLACE(0x1405a8770,leaf::Insert_Unsigned_Byte_MV);
void* Insert_Signed_Float_MV(void* self,void* result,const void* value) { return Insert_Integer<true,false,false,IntDouble>(self,result,value,0x140048860); }
REIMPL_REPLACE(0x1406de370,leaf::Insert_Signed_Float_MV);
std::uint64_t Erase_Unsigned_Key_MV(void* self,const void* key) { return Erase_Key<false>(self,key); }
REIMPL_REPLACE(0x14047f960,leaf::Erase_Unsigned_Key_MV);
std::uint64_t Erase_Signed_Key_MV(void* self,const void* key) { return Erase_Key<true>(self,key); }
REIMPL_REPLACE(0x1406ad620,leaf::Erase_Signed_Key_MV);

void Rehash_Composite_Key_MV(void* self,std::uint64_t requested) {
    auto* map=static_cast<HashTable<CompositeKey>*>(self);
    if(requested>(std::uint64_t{1}<<59)) {
        reimpl::call<void>(0x1407408dc,reimpl::at<const char>(0x140800788)); __assume(0);
    }
    auto* head=map->Head;
    const std::uint64_t count=std::uint64_t{1}<<(std::bit_width((requested-1)|1ULL)&63);
    Assign_Qword_Storage_KO(&map->Buckets,count*2,reinterpret_cast<std::uint64_t>(head));
    map->Mask=count-1; map->Count=count;
    for(auto* n=map->Head->Next;n!=head;) {
        auto* next=n->Next;
        std::uint64_t hash=0xcbf29ce484222325ULL;
        const auto* chars=reinterpret_cast<const std::uint8_t*>(n->Value.Text.c_str());
        for(std::uint64_t i=0;i<n->Value.Text.Size;++i) hash=(hash^chars[i])*0x100000001b3ULL;
        auto& bucket=map->Buckets.First[((n->Value.Number^0xdeadbeefULL)+hash)&map->Mask];
        auto* first=bucket.First;
        if(first==head) { bucket.First=n; bucket.Last=n; n=next; continue; }
        auto less=[&](HashNode<CompositeKey>* other) {
            return n->Value.Number<other->Value.Number || (n->Value.Number==other->Value.Number &&
                (String_Less_Skip_First_IY(nullptr,&n->Value.Text,&other->Value.Text)&0xff)!=0);
        };
        auto* last=bucket.Last;
        if(!less(last)) {
            auto* before=last->Next;
            if(before!=n) Splice(n,next,before);
            bucket.Last=n;
        } else {
            for(;;) {
                if(first==last) { Splice(n,next,last); bucket.First=n; break; }
                last=last->Prev;
                if(!less(last)) { Splice(n,next,last->Next); break; }
            }
        }
        n=next;
    }
}
REIMPL_REPLACE(0x1404e0270,leaf::Rehash_Composite_Key_MV);

bool Save_Timed_Maps_MV(void* self,void* writer) {
    if(!writer) return false;
    auto* maps=static_cast<TimedMaps*>(self); auto* w=static_cast<ChunkWriterClass*>(writer);
    bool ok=true;
    for(std::uint32_t i=0;i<11;++i) {
        ok=w->Begin_Chunk(i==0 ? 0 : i+1)&ok;
        ok=Save_Timed_Record_Map_KX(&maps->Maps[i],w)&ok;
        ok=w->End_Chunk()&ok;
    }
    return ok;
}
REIMPL_REPLACE(0x1405367e0,leaf::Save_Timed_Maps_MV);
bool Save_Spatial_Collection_MV(void* self,void* writer) {
    auto* object=static_cast<SpatialCollection*>(self); auto* w=static_cast<ChunkWriterClass*>(writer);
    bool ok=w->Begin_Chunk(0);
    auto save=[&](std::uint8_t id,const void* data,std::int32_t bytes) {
        ok=w->Begin_Micro_Chunk(id)&ok; ok=w->Write(data,bytes,nullptr)&ok; ok=w->End_Micro_Chunk()&ok;
    };
    save(0,&object->Value20,4); save(2,&object->Value18,4); save(3,&object->Value1c,4); save(1,&object->Flag24,1);
    save(4,&object->Value28,4); save(5,&object->Value2c,4); save(6,&object->Flag30,1); save(7,&object->Flag31,1);
    ok=w->End_Chunk()&ok; ok=w->Begin_Chunk(1)&ok;
    std::uint32_t i=0;
    if(object->Objects.size()!=0) do {
        ok=w->Begin_Chunk(2)&ok; ok=Save_Spatial_Owner_MD(object->Objects.First[i],writer)&ok; ok=w->End_Chunk()&ok; ++i;
    } while(i<object->Objects.size());
    return w->End_Chunk()&ok;
}
REIMPL_REPLACE(0x1405d83e0,leaf::Save_Spatial_Collection_MV);

float Measure_Clamped_Path_MV(void* self,const void* point,const void* a,const void* b) {
    auto* policy=static_cast<PathPolicy*>(self); const auto* start=static_cast<const Point*>(point);
    Point first; Clamp(self,&first,start,a,b);
    const auto dx=static_cast<std::int32_t>(static_cast<std::uint32_t>(first.X)-static_cast<std::uint32_t>(start->X));
    const auto dy=static_cast<std::int32_t>(static_cast<std::uint32_t>(first.Y)-static_cast<std::uint32_t>(start->Y));
    const float fx=static_cast<float>(dx),fy=static_cast<float>(dy);
    float distance=foundation::Square_Root(fy*fy+fx*fx);
    if(policy->Clearance>20.0f) {
        Point second; Clamp(self,&second,&first,b,a);
        Triple end=World(second),begin=World(*start),first_world=World(first),second_world=World(second);
        const float c1=Clearance(self,&begin,&end);
        const float c2=Clearance(self,&second_world,&first_world);
        first_world.Z=0; second_world.Z=0;
        if(c2>c1) { second_world=World(second); first_world=World(*start); }
        else { second_world=World(first); first_world=World(second); }
        const float clearance=Clearance(self,&first_world,&second_world);
        if(policy->Clearance>clearance) {
            float scale=policy->Clearance/clearance;
            scale+=1.0f; scale+=0.1f;
            distance=distance*scale; distance+=15.0f;
        }
    }
    if(policy->Threat) {
        const float f1=Path_Cell_Threat_Multiplier_CM(self,&start->X);
        const float f2=Path_Cell_Threat_Multiplier_CM(self,&first.X);
        distance*=f1>f2 ? f1 : f2;
    }
    return distance;
}
REIMPL_REPLACE(0x1405a1e70,leaf::Measure_Clamped_Path_MV);
} // namespace leaf

namespace {
// Intrusive owner list: sentinel at record+8, reverse traversal from record+0x10.
struct RatingObject;
struct RatingLink { RatingLink* Next; RatingLink* Prev; std::uint64_t Unknown10; void* Embedded; };
struct RatingGroup { std::uint64_t Unknown00; RatingLink Sentinel; std::uint8_t Pad28[0x20]; };
struct RatingOwner {
    std::uint8_t Pad00[0x38]; RatingGroup All; std::uint8_t Pad80[0x48]; RatingGroup* Groups;
    std::uint8_t PadD0[0x380]; DynamicVectorClass<RatingObject*> Scratch;
};
struct RatingParent { std::uint8_t Pad[0x337]; std::int8_t State; };
struct RatingObject {
    std::uint8_t Pad00[0x18]; std::uint8_t Embedded[0x40]; std::int32_t Id;
    std::uint8_t Pad5c[0x23c]; void* Type; std::uint8_t Pad2a0[0x10]; RatingParent* Parent;
    std::uint8_t Pad2b8[0xe8]; std::uint8_t Flags;
};
static_assert(offsetof(RatingLink, Next)==0 && offsetof(RatingLink, Prev)==8 && offsetof(RatingLink, Embedded)==0x18);
static_assert(sizeof(RatingGroup)==0x48 && offsetof(RatingGroup, Sentinel)==8);
static_assert(offsetof(RatingOwner, All)==0x38 && offsetof(RatingOwner, Groups)==0xc8 && offsetof(RatingOwner, Scratch)==0x450);
static_assert(offsetof(RatingParent, State)==0x337);
static_assert(offsetof(RatingObject, Embedded)==0x18 && offsetof(RatingObject, Id)==0x58);
static_assert(offsetof(RatingObject, Type)==0x298 && offsetof(RatingObject, Parent)==0x2b0 && offsetof(RatingObject, Flags)==0x3a0);

std::int32_t Table_Count() {
    return static_cast<std::int32_t>(static_cast<std::int64_t>(*::players::Primary_Field<std::uintptr_t, 0x8>()-*::players::Primary_Field<std::uintptr_t>())>>3);
}
std::int32_t Truncate(float value) { return _mm_cvttss_si32(_mm_set_ss(value)); }
// Weighted-effect records and policy consumed by 0x14072b3e0.
struct EffectRecord { std::uint64_t Id; double Value; std::uint64_t Unknown10; };
struct EffectPolicy { std::uint8_t Pad00[0x50]; void* Owner; std::uint8_t Pad58[0x144]; std::int32_t Key; };
static_assert(sizeof(EffectRecord)==0x18 && offsetof(EffectRecord, Id)==0 && offsetof(EffectRecord, Value)==8);
static_assert(offsetof(EffectPolicy, Owner)==0x50 && offsetof(EffectPolicy, Key)==0x19c);
} // namespace
namespace leaf {
float Sum_Eligible_Object_Ratings_MV(void* self,std::int32_t group,std::uint8_t parent_filter,std::uint8_t mode_filter) {
    auto* owner=static_cast<RatingOwner*>(self); owner->Scratch.ActiveCount=0;
    auto* selected=group==-1 ? &owner->All : &owner->Groups[group];
    auto* sentinel=&selected->Sentinel;
    for(auto* link=sentinel->Prev;link!=sentinel;link=link->Prev) {
        auto* object=link->Embedded ? reinterpret_cast<RatingObject*>(static_cast<std::uint8_t*>(link->Embedded)-offsetof(RatingObject,Embedded)) : nullptr;
        if(object->Id==-1) continue;
        auto& scratch=owner->Scratch;
        if(scratch.ActiveCount>=scratch.VectorMax) {
            const auto capacity=scratch.VectorMax;
            const auto growth=capacity/10<10 ? 10 : capacity/10;
            Resize_Pointer_Vector_BV(&scratch,static_cast<std::uint32_t>(capacity+growth),0,1);
        }
        scratch.Vector[scratch.ActiveCount]=object; ++scratch.ActiveCount;
        if(scratch.ActiveCount>=INT32_MAX) break;
    }
    auto* scratch=&owner->Scratch;
    if(!scratch) return 0.0f;
    float sum=0.0f;
    for(std::int32_t i=0;i<scratch->ActiveCount;++i) {
        auto* object=scratch->Vector[i];
        if(!object || (object->Flags&0xc2)!=0) continue;
        if(mode_filter==1 && leaf::Type_Mode_Flag_O(object->Type,-1)==0) continue;
        if(parent_filter==1 && object->Parent && object->Parent->State!=-1) continue;
        sum+=Get_Type_Scaled_Value_MC(object->Type);
    }
    return sum;
}
REIMPL_REPLACE(0x1402ab6c0,leaf::Sum_Eligible_Object_Ratings_MV);



void Select_Weighted_Effect_MV(void*,void* policy,void* type,void* candidates,void* baseline,float* best,std::uint32_t* index,float scale,std::uint8_t force) {
    auto* config=static_cast<EffectPolicy*>(policy);
    auto* list=static_cast<game_stl::Vector<EffectRecord>*>(candidates);
    auto* comparison=static_cast<game_stl::Vector<EffectRecord>*>(baseline);
    const float rating=Get_Type_Scaled_Value_MC(type);
    // JAE on 0 versus rating permits unordered values to enter.
    if(0.0f>=rating) return;
    std::uint32_t i=0;
    if(list->size()==0) return;
    do {
        auto* first=list->First;
        const auto id=first[i].Id;
        float value=static_cast<float>(first[i].Value);
        if(id!=0 && !(0.0f>=value)) {
            float weight=static_cast<float>(Average_Effect_Values_LA(type,config->Owner,id));
            if(config->Key!=-1) weight*=static_cast<float>(Nested_Type_Weight_KT(type,config->Key));
            if(!(0.0f>=weight)) {
                bool allowed=force!=0;
                if(!allowed) {
                    const float target=static_cast<float>(comparison->First[i].Value)*scale;
                    if(!(target>=value)) {
                        const auto count=Field_Pair_By_Index(type,0);
                        if(count<=0 || engine::config::Current_Production_Configuration().AI_Uses_Pop_Cap==0) allowed=true;
                        else {
                            const auto divisor=Field_Pair_By_Index(type,0);
                            const float product=weight*rating;
                            const float reduction=static_cast<float>(*engine::ai::Selection_Cache_Value<std::int32_t>(engine::ai::Selection_Value::PopulationCapacity)/divisor)*product;
                            allowed=!(value-reduction>target);
                        }
                    }
                }
                if(allowed) {
                    const float product=weight*rating;
                    float remainder=value-product;
                    value=value>product ? value : product; // MAXSS selects second for unordered/equal.
                    remainder=remainder>0.0f ? remainder : 0.0f;
                    const float ratio=remainder/value;
                    const float negative=std::bit_cast<float>(std::bit_cast<std::uint32_t>(ratio)^0x80000000U);
                    const float square=ratio*negative;
                    float score=static_cast<float>(static_cast<double>(square)+1.0);
                    if(!(score>0.0f)) score=0.0f;
                    score*=weight;
                    if(score>*best) { *best=score; *index=i; }
                }
            }
        }
        ++i;
    } while(i<list->size());
}
REIMPL_REPLACE(0x14072b3e0,leaf::Select_Weighted_Effect_MV);
} // namespace leaf
