#include "game/story/dialog_runtime.hpp"
#include <windows.h>
namespace {
constexpr char Rebel_Format[]="RC0%2.2d_MON%2.2d0";
constexpr char Rebel_Portrait[]="Mon_Mothma.tga";
constexpr char Rebel_Text[]="TEXT_STORY_TRANSMISSION_17";
constexpr char Rebel_Intro[]="RC001_MON330";
constexpr char Rebel_Outro[]="RC001_MON310";
constexpr char Empire_Format[]="EC0%2.2d_TAR%2.2d0";
constexpr char Empire_Portrait[]="Tarkin.tga";
constexpr char Empire_Text[]="TEXT_STORY_TRANSMISSION_18";
constexpr char Empire_Intro[]="EC001_TAR330";
constexpr char Empire_Outro[]="EC001_TAR310";
}
#include "game/foundation/byte_memory.hpp"
#include "game/ai/hint_sets.hpp"
#include "game/factions/database_runtime.hpp"
#include "game/xml/document.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/config/game_constants.hpp"
#include "game/simulation/auto_resolve.hpp"
#include "game/foundation/property_registry.hpp"
#include <cstdlib>
#include "game/foundation/property_registry.hpp"
#include "game/foundation/name_references.hpp"
#include "game/modes/manager.hpp"
#include "game/simulation/frame_synchronizer.hpp"
#include "game/foundation/string_case.hpp"
// Ready-retry leaf group ks. Original names unknown except RTTI AutoResolveClass.
#include "game/players/registry_access.hpp"
#include "game/leaf/leaf_ks/leaf_api_ks.hpp"
#include "core/hook.hpp"
#include "game/io/dynamic_vector.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/audio/sfx_event_reference.hpp"
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_br/leaf_api_br.hpp"
#include "game/leaf/leaf_bs/leaf_api_bs.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_ce/leaf_api_ce.hpp"
#include "game/leaf/leaf_cm/leaf_api_cm.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_jm/leaf_api_jm.hpp"
#include "game/leaf/leaf_jz/leaf_api_jz.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/statics/singletons.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <string>
#include <xmmintrin.h>
#include <intrin.h>
std::int64_t Name_Hash_Schrage(std::uint64_t unused, const std::string* name);
namespace {
// Fields evidenced by 488890 (signal source +38, children +f8, type +298),
// 508f00 (ID +50) and 534c60 (embedded world link +18).
struct ObjectTypeKS {
    std::uint8_t Pad00[0x13];
    std::uint8_t SignalFlagA;
    std::uint8_t SignalFlagB;
    std::uint8_t Pad15[0x1e20-0x15];
    float Eligibility;
};
static_assert(offsetof(ObjectTypeKS, SignalFlagA)==0x13);
static_assert(offsetof(ObjectTypeKS, SignalFlagB)==0x14);
static_assert(offsetof(ObjectTypeKS, Eligibility)==0x1e20);
struct ObjectKS;
struct ChildArrayKS {
    std::uint8_t Pad00[0x20];
    ObjectKS** Elements;
    std::int32_t Count;
};
static_assert(offsetof(ChildArrayKS, Elements)==0x20);
static_assert(offsetof(ChildArrayKS, Count)==0x28);
struct ObjectKS {
    std::uint8_t Pad00[0x18];
    std::uint8_t WorldLink[0x20];
    std::uint8_t SignalSource[0x18];
    std::uint32_t Id;
    std::uint8_t Pad54[0xf8-0x54];
    ChildArrayKS* Children;
    std::uint8_t Pad100[0x298-0x100];
    ObjectTypeKS* Type;
};
static_assert(offsetof(ObjectKS, WorldLink)==0x18);
static_assert(offsetof(ObjectKS, SignalSource)==0x38);
static_assert(offsetof(ObjectKS, Id)==0x50);
static_assert(offsetof(ObjectKS, Children)==0xf8);
static_assert(offsetof(ObjectKS, Type)==0x298);
// Int-key hash tables use doubly linked nodes and {first,last} buckets.
template<class Node> struct BucketKS { Node* First; Node* Last; };
struct IntValueNodeKS {
    IntValueNodeKS* Next;
    IntValueNodeKS* Prev;
    std::int32_t Key;
    std::uint32_t Pad14;
    std::uint64_t Value;
};
static_assert(offsetof(IntValueNodeKS, Next)==0);
static_assert(offsetof(IntValueNodeKS, Prev)==8);
static_assert(offsetof(IntValueNodeKS, Key)==0x10);
static_assert(offsetof(IntValueNodeKS, Value)==0x18);
struct OwnedMapKS {
    std::uint8_t Pad00[0x30];
    IntValueNodeKS* Head;
    std::uint64_t Size;
    BucketKS<IntValueNodeKS>* Buckets;
    std::uint8_t Pad48[0x10];
    std::uint64_t Mask;
    std::uint8_t Pad60[8];
    std::uint64_t DefaultValue;
    std::uint64_t CurrentValue;
};
static_assert(offsetof(OwnedMapKS, Head)==0x30);
static_assert(offsetof(OwnedMapKS, Size)==0x38);
static_assert(offsetof(OwnedMapKS, Buckets)==0x40);
static_assert(offsetof(OwnedMapKS, Mask)==0x58);
static_assert(offsetof(OwnedMapKS, DefaultValue)==0x68);
static_assert(offsetof(OwnedMapKS, CurrentValue)==0x70);
std::uint64_t Int_Hash_KS(std::uint32_t key) {
    const std::uint32_t x=(key^0xdeadbeefu)&0x7fffffffu;
    const std::int32_t h=static_cast<std::int32_t>((x%127773u)*16807u-(x/127773u)*2836u);
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(h<0 ? h+0x7fffffff : h));
}
// Map of expiring 0x30-byte records: unsigned expiry +4, object key +10.
struct ExpiringRecordKS {
    std::uint32_t State;
    std::uint32_t Expiry;
    std::uint64_t Data;
    std::uint8_t ObjectKey[0x20];
};
static_assert(sizeof(ExpiringRecordKS)==0x30);
static_assert(offsetof(ExpiringRecordKS, Expiry)==4);
static_assert(offsetof(ExpiringRecordKS, ObjectKey)==0x10);
struct ExpiringTreeNodeKS {
    ExpiringTreeNodeKS* Left;
    ExpiringTreeNodeKS* Parent;
    ExpiringTreeNodeKS* Right;
    std::uint8_t Color;
    std::uint8_t IsNil;
    std::uint8_t Pad1a[0xe];
    game_stl::Vector<ExpiringRecordKS> Records;
};
static_assert(offsetof(ExpiringTreeNodeKS, Left)==0);
static_assert(offsetof(ExpiringTreeNodeKS, Parent)==8);
static_assert(offsetof(ExpiringTreeNodeKS, Right)==0x10);
static_assert(offsetof(ExpiringTreeNodeKS, IsNil)==0x19);
static_assert(offsetof(ExpiringTreeNodeKS, Records)==0x28);
struct ExpiringTreeKS { ExpiringTreeNodeKS* Head; };
static_assert(offsetof(ExpiringTreeKS, Head)==0);
// Anchor record: value +0, tangent +c, anchor sentinel +2c.
struct AnchorKS {
    float Value[3];
    float Tangent[3];
    std::uint8_t Pad18[0x14];
    std::int32_t AnchorId;
};
static_assert(offsetof(AnchorKS, Value)==0);
static_assert(offsetof(AnchorKS, Tangent)==0xc);
static_assert(offsetof(AnchorKS, AnchorId)==0x2c);
struct SegmentOwnerKS {
    std::uint8_t Pad00[0x1bc];
    std::uint8_t Ready;
    std::uint8_t Pad1bd[3];
    std::uint32_t CurrentSegment;
    float Rotation[3];
    std::uint8_t Pad1d0[8];
    std::int32_t SegmentCount;
    std::uint8_t Pad1dc[4];
    DynamicVectorClass<float[3]> Start;
    DynamicVectorClass<float[3]> End;
    DynamicVectorClass<float[3]> StartTangent;
    DynamicVectorClass<float[3]> EndTangent;
    DynamicVectorClass<float> Weight;
    DynamicVectorClass<float> CumulativeWeight;
};
static_assert(offsetof(SegmentOwnerKS, Ready)==0x1bc);
static_assert(offsetof(SegmentOwnerKS, CurrentSegment)==0x1c0);
static_assert(offsetof(SegmentOwnerKS, Rotation)==0x1c4);
static_assert(offsetof(SegmentOwnerKS, SegmentCount)==0x1d8);
static_assert(offsetof(SegmentOwnerKS, Start)==0x1e0);
static_assert(offsetof(SegmentOwnerKS, End)==0x1f8);
static_assert(offsetof(SegmentOwnerKS, StartTangent)==0x210);
static_assert(offsetof(SegmentOwnerKS, EndTangent)==0x228);
static_assert(offsetof(SegmentOwnerKS, Weight)==0x240);
static_assert(offsetof(SegmentOwnerKS, CumulativeWeight)==0x258);
// Stack key constructed by 4ab160/350, fully specified through byte +52.
struct OffsetKeyKS {
    float Position[3];
    float Tangent[3];
    float Offset[3];
    std::uint32_t Time;
    std::uint32_t Mode;
    std::uint32_t ObjectId;
    std::int32_t AnchorId;
    std::uint32_t State;
    float Blend;
    std::uint32_t Extra[4];
    std::uint32_t Duration;
    std::uint8_t Enabled;
    std::uint8_t InvertedFlag;
    std::uint8_t Attached;
};
static_assert(sizeof(OffsetKeyKS)==0x54);
static_assert(offsetof(OffsetKeyKS, Position)==0);
static_assert(offsetof(OffsetKeyKS, Tangent)==0xc);
static_assert(offsetof(OffsetKeyKS, Offset)==0x18);
static_assert(offsetof(OffsetKeyKS, Time)==0x24);
static_assert(offsetof(OffsetKeyKS, Mode)==0x28);
static_assert(offsetof(OffsetKeyKS, ObjectId)==0x2c);
static_assert(offsetof(OffsetKeyKS, AnchorId)==0x30);
static_assert(offsetof(OffsetKeyKS, State)==0x34);
static_assert(offsetof(OffsetKeyKS, Blend)==0x38);
static_assert(offsetof(OffsetKeyKS, Extra)==0x3c);
static_assert(offsetof(OffsetKeyKS, Duration)==0x4c);
static_assert(offsetof(OffsetKeyKS, Enabled)==0x50);
static_assert(offsetof(OffsetKeyKS, InvertedFlag)==0x51);
static_assert(offsetof(OffsetKeyKS, Attached)==0x52);
struct KeyOwnerKS {
    DynamicVectorClass<OffsetKeyKS> PositionKeys;
    DynamicVectorClass<OffsetKeyKS> RotationKeys;
    std::uint8_t Pad30[0x78];
    float Rotation[3];
    float Position[3];
    std::uint8_t Padc0[0x94];
    std::uint32_t Time;
    std::uint8_t Pad158[8];
    void* Active;
};
static_assert(offsetof(KeyOwnerKS, PositionKeys)==0);
static_assert(offsetof(KeyOwnerKS, RotationKeys)==0x18);
static_assert(offsetof(KeyOwnerKS, Rotation)==0xa8);
static_assert(offsetof(KeyOwnerKS, Position)==0xb4);
static_assert(offsetof(KeyOwnerKS, Time)==0x154);
static_assert(offsetof(KeyOwnerKS, Active)==0x160);
// Nested unordered maps, outer 0x70-byte nodes, inner 0x20-byte nodes.
struct InnerNodeKS { InnerNodeKS* Next; InnerNodeKS* Prev; std::uint64_t Key; std::uint64_t Value; };
static_assert(sizeof(InnerNodeKS)==0x20);
struct NameNodeKS {
    NameNodeKS* Next;
    NameNodeKS* Prev;
    game_stl::String Name;
    std::uint8_t Pad30[8];
    InnerNodeKS* InnerHead;
    std::uint64_t InnerSize;
    game_stl::Vector<void*> InnerBuckets;
    std::uint8_t Pad60[0x10];
};
static_assert(sizeof(NameNodeKS)==0x70);
static_assert(offsetof(NameNodeKS, Next)==0);
static_assert(offsetof(NameNodeKS, Prev)==8);
static_assert(offsetof(NameNodeKS, Name)==0x10);
static_assert(offsetof(NameNodeKS, InnerHead)==0x38);
static_assert(offsetof(NameNodeKS, InnerBuckets)==0x48);
struct NameMapKS {
    std::uint8_t Pad00[8];
    NameNodeKS* Head;
    std::uint64_t Size;
    game_stl::Vector<void*> Buckets;
};
static_assert(offsetof(NameMapKS, Head)==8);
static_assert(offsetof(NameMapKS, Buckets)==0x18);
struct PointerPairOwnerKS {
    std::uint8_t Pad00[0x150];
    DynamicVectorClass<void*> First;
    DynamicVectorClass<void*> Second;
};
static_assert(offsetof(PointerPairOwnerKS, First)==0x150);
static_assert(offsetof(PointerPairOwnerKS, Second)==0x168);
// 4c0420: pointers to resource tables and faction-dependent transmission text.
using ResourceTableKS=engine::story::Random_Plot_Resource_Table;
using TransmissionKS=engine::story::Random_Plot_State;
struct FactionOwnerKS { std::uint8_t Pad00[0x68]; void* Faction; };
static_assert(offsetof(FactionOwnerKS, Faction)==0x68);
struct RegisteredPointerKS { void* Pointer; std::uint64_t Data; };
static_assert(sizeof(RegisteredPointerKS)==0x10);
static_assert(offsetof(RegisteredPointerKS, Pointer)==0);
struct CompositeKeyKS { std::uint64_t Key; game_stl::String Name; };
static_assert(offsetof(CompositeKeyKS, Key)==0);
static_assert(offsetof(CompositeKeyKS, Name)==8);
struct CompositeNodeKS {
    CompositeNodeKS* Next;
    CompositeNodeKS* Prev;
    CompositeKeyKS Key;
};
static_assert(offsetof(CompositeNodeKS, Next)==0);
static_assert(offsetof(CompositeNodeKS, Prev)==8);
static_assert(offsetof(CompositeNodeKS, Key)==0x10);
struct CompositeMapKS {
    std::uint8_t Comparator;
    std::uint8_t ComparatorState;
    std::uint8_t Pad02[6];
    CompositeNodeKS* Head;
    std::uint8_t Pad10[8];
    BucketKS<CompositeNodeKS>* Buckets;
    std::uint8_t Pad20[0x10];
    std::uint64_t Mask;
};
static_assert(offsetof(CompositeMapKS, ComparatorState)==1);
static_assert(offsetof(CompositeMapKS, Head)==8);
static_assert(offsetof(CompositeMapKS, Buckets)==0x18);
static_assert(offsetof(CompositeMapKS, Mask)==0x30);
struct BucketResultKS { CompositeNodeKS* Position; CompositeNodeKS* Found; };
static_assert(offsetof(BucketResultKS, Position)==0);
static_assert(offsetof(BucketResultKS, Found)==8);
struct IntMapKS {
    std::uint8_t Pad00[8];
    IntValueNodeKS* Head;
    std::uint8_t Pad10[8];
    BucketKS<IntValueNodeKS>* Buckets;
    std::uint8_t Pad20[0x10];
    std::uint64_t Mask;
};
static_assert(offsetof(IntMapKS, Head)==8);
static_assert(offsetof(IntMapKS, Buckets)==0x18);
static_assert(offsetof(IntMapKS, Mask)==0x30);
struct GlobalNameNodeKS {
    GlobalNameNodeKS* Next;
    GlobalNameNodeKS* Prev;
    game_stl::String Name;
    IntMapKS Values;
};
static_assert(offsetof(GlobalNameNodeKS, Prev)==8);
static_assert(offsetof(GlobalNameNodeKS, Name)==0x10);
static_assert(offsetof(GlobalNameNodeKS, Values)==0x30);
struct GlobalNameMapKS {
    std::uint8_t Comparator;
    std::uint8_t Pad01[7];
    GlobalNameNodeKS* Head;
    std::uint8_t Pad10[8];
    BucketKS<GlobalNameNodeKS>* Buckets;
    std::uint8_t Pad20[0x10];
    std::uint64_t Mask;
};
static_assert(offsetof(GlobalNameMapKS, Comparator)==0);
static_assert(offsetof(GlobalNameMapKS, Head)==8);
static_assert(offsetof(GlobalNameMapKS, Buckets)==0x18);
static_assert(offsetof(GlobalNameMapKS, Mask)==0x30);
struct IntListNodeKS {
    IntListNodeKS* Next;
    IntListNodeKS* Prev;
    std::int32_t Key;
    std::uint8_t Pad14[4];
    game_stl::Vector<std::uint32_t> Ids;
};
static_assert(offsetof(IntListNodeKS, Prev)==8);
static_assert(offsetof(IntListNodeKS, Key)==0x10);
static_assert(offsetof(IntListNodeKS, Ids)==0x18);
struct ListLookupOwnerKS {
    std::uint8_t Pad00[0x80];
    IntListNodeKS* Head;
    std::uint8_t Pad88[8];
    BucketKS<IntListNodeKS>* Buckets;
    std::uint8_t Pad98[0x10];
    std::uint64_t Mask;
};
static_assert(offsetof(ListLookupOwnerKS, Head)==0x80);
static_assert(offsetof(ListLookupOwnerKS, Buckets)==0x90);
static_assert(offsetof(ListLookupOwnerKS, Mask)==0xa8);
struct NameInputKS { const char* Name; std::uint8_t Pad08[0x18]; };
static_assert(sizeof(NameInputKS)==0x20);
static_assert(offsetof(NameInputKS, Name)==0);
struct NameIndexKS { std::uint32_t Hash; std::uint32_t Index; };
static_assert(sizeof(NameIndexKS)==8);
// Heap records are 0x28 bytes. The +4c/+74 accesses are keys of the two
// children at indices 2*hole+1 and 2*hole+2, both with key offset +24.
struct HeapTailKS { std::uint32_t Data; float Key; };
static_assert(offsetof(HeapTailKS, Key)==4);
struct HeapRecordKS { std::uint64_t Data[4]; HeapTailKS Tail; };
static_assert(sizeof(HeapRecordKS)==0x28);
static_assert(offsetof(HeapRecordKS, Tail)==0x20);
void Copy_Heap_Record_KS(HeapRecordKS* dst, const HeapRecordKS* src) {
    _mm_storeu_ps(reinterpret_cast<float*>(dst), _mm_loadu_ps(reinterpret_cast<const float*>(src)));
    _mm_storeu_ps(reinterpret_cast<float*>(dst->Data+2), _mm_loadu_ps(reinterpret_cast<const float*>(src->Data+2)));
    const HeapTailKS tail=src->Tail;
    dst->Tail=tail;
}
struct SoundOwnerKS {
    game_stl::String Name;
    std::uint8_t Pad20[0x10];
    game_stl::String Description;
    std::uint8_t Pad50[8];
    game_stl::Vector<game_stl::String> Strings[4];
    std::uint8_t Padb8[0x30];
    game_stl::String SoundName;
    std::uint8_t Pad108[8];
    SFXEventReferenceClass Sound;
};
static_assert(offsetof(SoundOwnerKS, Name)==0);
static_assert(offsetof(SoundOwnerKS, Description)==0x30);
static_assert(offsetof(SoundOwnerKS, Strings)==0x58);
static_assert(offsetof(SoundOwnerKS, SoundName)==0xe8);
static_assert(offsetof(SoundOwnerKS, Sound)==0x110);
struct WorldLinkKS {
    WorldLinkKS* Prev;
    WorldLinkKS* Next;
    std::uint8_t Pad10[8];
    std::uint8_t* EmbeddedObjectLink;
};
static_assert(offsetof(WorldLinkKS, Next)==8);
static_assert(offsetof(WorldLinkKS, EmbeddedObjectLink)==0x18);
struct WorldKS { std::uint8_t Pad00[0x2f0]; WorldLinkKS Objects; };
static_assert(offsetof(WorldKS, Objects)==0x2f0);
struct WorldOwnerKS { std::uint8_t Pad00[0x18]; WorldKS* World; };
static_assert(offsetof(WorldOwnerKS, World)==0x18);
struct CollectorKS {
    std::uint8_t Pad00[0x1c];
    std::uint32_t OwnerId;
    std::uint8_t Pad20[0x28];
    DynamicVectorClass<void*> Objects;
};
static_assert(offsetof(CollectorKS, OwnerId)==0x1c);
static_assert(offsetof(CollectorKS, Objects)==0x48);
} // namespace

namespace leaf {
std::uintptr_t Connect_Object_And_Children_KS(void* listener, void* object) {
    auto* self=static_cast<ObjectKS*>(object);
    ChildArrayKS* children=self->Children;
    if (children) {
        for (std::int32_t i=0; i<children->Count; ++i) {
            ObjectKS* child=children->Elements[i];
            if (child && (child->Type->SignalFlagA || child->Type->SignalFlagB)) {
                for (const std::uint32_t tag : {0x1au,0x25u,0x27u})
                    Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),child->SignalSource,listener,tag);
            }
        }
    }
    for (const std::uint32_t tag : {0x1au,0x25u,0x27u})
        Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),self->SignalSource,listener,tag);
    return Find_Dword_Key_Or_Return_Self_JZ(statics::Signal_Generator(),self->SignalSource,listener,0x22);
}
REIMPL_REPLACE(0x140488890, leaf::Connect_Object_And_Children_KS);
void Clear_Owned_Name_Map_KS(void* object) {
    auto* self=static_cast<OwnedMapKS*>(object);
    while (self->Size) {
        IntValueNodeKS* node=self->Head->Next;
        if (node->Value) {
            auto* value=reinterpret_cast<void*>(node->Value);
            Tidy_Two_Game_Strings_JL(value);
            game_stl::Game_Delete(value,0x58);
        }
        auto* bucket=&self->Buckets[Int_Hash_KS(static_cast<std::uint32_t>(node->Key))&self->Mask];
        if (bucket->Last==node) {
            if (bucket->First==node) bucket->First=bucket->Last=self->Head;
            else bucket->Last=node->Prev;
        } else if (bucket->First==node) bucket->First=node->Next;
        auto* next=node->Next;
        --self->Size;
        node->Prev->Next=next;
        next->Prev=node->Prev;
        game_stl::Game_Delete(node,0x20);
    }
    self->CurrentValue=self->DefaultValue;
    Clear_Tree_And_Identity_Owner_KS_Entry(object);
}
REIMPL_REPLACE(0x14048c510, leaf::Clear_Owned_Name_Map_KS);
bool Remove_Expired_Key_Records_KS(void* object) {
    auto* self=static_cast<ExpiringTreeKS*>(object);
    auto* node=self->Head->Left;
    if (node==self->Head) return false;
    const auto cutoff=static_cast<std::uint32_t>(Get_Registry_Value10());
    std::int32_t removed=0;
    while (node!=self->Head) {
        auto* current=node->Records.First;
        auto* end=node->Records.Last;
        auto* following=current==end ? current : current+1;
        while (current!=end) {
            if (current->Expiry<cutoff) {
                for (auto* src=following; src!=end; ++src) {
                    auto* dst=src-1;
                    _mm_storeu_ps(reinterpret_cast<float*>(dst),_mm_loadu_ps(reinterpret_cast<const float*>(src)));
                    _mm_storeu_ps(reinterpret_cast<float*>(dst->ObjectKey),_mm_loadu_ps(reinterpret_cast<const float*>(src->ObjectKey)));
                    _mm_storeu_ps(reinterpret_cast<float*>(dst->ObjectKey+0x10),_mm_loadu_ps(reinterpret_cast<const float*>(src->ObjectKey+0x10)));
                }
                Clear_Object_Key_Record((node->Records.Last-1)->ObjectKey);
                --node->Records.Last;
                end=node->Records.Last;
                ++removed;
            } else { ++current; ++following; }
        }
        if (!node->Right->IsNil) {
            node=node->Right;
            while (!node->Left->IsNil) node=node->Left;
        } else {
            auto* parent=node->Parent;
            while (!parent->IsNil && node==parent->Right) { node=parent; parent=parent->Parent; }
            node=parent;
        }
    }
    return removed>0;
}
REIMPL_REPLACE(0x140497bd0, leaf::Remove_Expired_Key_Records_KS);
float* Interpolate_Hermite_Anchors_KS(void* self, const void* a, const void* b, float t, float* out, std::uint8_t alternate) {
    const auto* first=static_cast<const AnchorKS*>(a);
    const auto* second=static_cast<const AnchorKS*>(b);
    if (first->AnchorId!=-1 || second->AnchorId!=-1)
        return Interpolate_Effect_Anchors_CM(self,a,b,t,out,alternate);
    // .rdata 8007d4=2, 8007d8=3, 7ffaf8=1. Preserve each SSE sum's order.
    const float square=t*t;
    const float cube=square*t;
    const float h00=(cube*2.0f-square*3.0f)+1.0f;
    const float h01=square*3.0f-cube*2.0f;
    const float h10=(cube-square*2.0f)+t;
    const float h11=cube-square;
    const float z=((h00*first->Value[2]+h01*second->Value[2])+h10*first->Tangent[2])+h11*second->Tangent[2];
    const float y=((h00*first->Value[1]+h01*second->Value[1])+h10*first->Tangent[1])+h11*second->Tangent[1];
    const float x=h11*second->Tangent[0]+(h10*first->Tangent[0]+(h01*second->Value[0]+h00*first->Value[0]));
    out[2]=z; out[1]=y; out[0]=x;
    return out;
}
REIMPL_REPLACE(0x14049aa40, leaf::Interpolate_Hermite_Anchors_KS);
void Reset_Rotation_Segments_KS(void* object, const float* rotation) {
    auto* self=static_cast<SegmentOwnerKS*>(object);
    self->SegmentCount=static_cast<std::int32_t>(static_cast<std::uint32_t>(*engine::simulation::Synchronizer_Field<std::int32_t,0x20>())+1u);
    Resize_Vector3_Vector_CE_Entry(&self->Start,self->SegmentCount,true,true);
    Resize_Vector3_Vector_CE_Entry(&self->End,self->SegmentCount,true,true);
    Resize_Vector3_Vector_CE_Entry(&self->StartTangent,self->SegmentCount,true,true);
    Resize_Vector3_Vector_CE_Entry(&self->EndTangent,self->SegmentCount,true,true);
    Resize_Dword_Vector_CE(&self->Weight,self->SegmentCount,true,true);
    Resize_Dword_Vector_CE(&self->CumulativeWeight,self->SegmentCount,true,true);
    self->CumulativeWeight.Vector[0]=0.0f;
    self->CurrentSegment=0;
    for (int axis=0; axis<3; ++axis) self->Rotation[axis]=rotation[axis];
    for (std::int32_t i=0; i<self->SegmentCount; ++i) {
        auto* start=&self->Start.Vector[i];
        for (int axis=0; axis<3; ++axis) (*start)[axis]=rotation[axis];
        auto* end=&self->End.Vector[i];
        start=&self->Start.Vector[i];
        for (int axis=0; axis<3; ++axis) (*end)[axis]=(*start)[axis];
        for (int axis=0; axis<3; ++axis) self->StartTangent.Vector[i][axis]=0.0f;
        for (int axis=0; axis<3; ++axis) self->EndTangent.Vector[i][axis]=0.0f;
        self->Weight.Vector[i]=static_cast<float>(i)/static_cast<float>(self->SegmentCount)+1.0f;
        float* cumulative=self->CumulativeWeight.Vector;
        const float* weights=self->Weight.Vector;
        cumulative[i]=i==0 ? weights[i] : cumulative[i-1]+weights[i];
    }
    self->Ready=1;
}
REIMPL_REPLACE(0x14049ff50, leaf::Reset_Rotation_Segments_KS);

} // namespace leaf
namespace {
// AutoResolveClass (RTTI 0x1408755b8). Constructor stores only these fields;
// the gaps deliberately retain their prior contents. Qwords at +84/+13c
// are pairs of adjacent dwords with four-byte alignment.
struct AutoResolveKS {
    void* VTable;
    std::uint16_t EmptyState_008;
    std::uint8_t EmptyState_00a;
    std::uint8_t Pad_00b[0x9];
    std::uint32_t InvalidIndex_014;
    std::uint8_t Pad_018[0x8];
    std::uint32_t EmptyState_020;
    std::uint8_t Pad_024[0x4];
    std::uint32_t EmptyState_028;
    std::uint8_t Pad_02c[0x34];
    std::uint64_t EmptyState_060;
    std::uint64_t EmptyState_068;
    std::uint64_t EmptyState_070;
    std::uint64_t EmptyState_078;
    std::uint32_t InvalidIndex_080;
    std::uint32_t EmptyState_084[2];
    std::uint8_t Pad_08c[0x4];
    std::uint64_t EmptyState_090;
    std::uint8_t EmptyState_098;
    std::uint8_t Pad_099[0x7];
    std::uint64_t EmptyState_0a0;
    std::uint8_t EmptyState_0a8;
    std::uint8_t Pad_0a9[0x7];
    std::uint64_t EmptyState_0b0;
    std::uint64_t EmptyState_0b8;
    std::uint64_t EmptyState_0c0;
    std::uint64_t EmptyState_0c8;
    std::uint64_t EmptyState_0d0;
    std::uint64_t EmptyState_0d8;
    std::uint64_t EmptyState_0e0;
    std::uint64_t EmptyState_0e8;
    std::uint64_t EmptyState_0f0;
    std::uint64_t EmptyState_0f8;
    std::uint64_t EmptyState_100;
    std::uint64_t EmptyState_108;
    std::uint64_t EmptyState_110;
    std::uint64_t EmptyState_118;
    std::uint64_t EmptyState_120;
    std::uint64_t EmptyState_128;
    std::uint64_t EmptyState_130;
    std::uint32_t InvalidIndex_138;
    std::uint32_t EmptyState_13c[2];
    std::uint8_t Pad_144[0x4];
    std::uint64_t EmptyState_148;
    std::uint8_t EmptyState_150;
    std::uint8_t Pad_151[0x7];
    std::uint64_t EmptyState_158;
    std::uint8_t EmptyState_160;
    std::uint8_t Pad_161[0x7];
    std::uint64_t EmptyState_168;
    std::uint64_t EmptyState_170;
    std::uint64_t EmptyState_178;
    std::uint64_t EmptyState_180;
    std::uint64_t EmptyState_188;
    std::uint64_t EmptyState_190;
    std::uint64_t EmptyState_198;
    std::uint64_t EmptyState_1a0;
    std::uint64_t EmptyState_1a8;
    std::uint64_t EmptyState_1b0;
    std::uint64_t EmptyState_1b8;
    std::uint64_t EmptyState_1c0;
    std::uint64_t EmptyState_1c8;
    std::uint64_t EmptyState_1d0;
    std::uint64_t EmptyState_1d8;
    std::uint64_t EmptyState_1e0;
    std::uint64_t EmptyState_1e8;
    std::uint32_t InvalidIndex_1f0;
    std::uint8_t Pad_1f4[0xc];
    std::uint64_t EmptyState_200;
    std::uint64_t EmptyState_208;
    std::uint64_t EmptyState_210;
    std::uint8_t Pad_218[0x8];
    std::uint64_t EmptyState_220;
    std::uint64_t EmptyState_228;
    std::uint64_t EmptyState_230;
    std::uint8_t Pad_238[0x8];
    std::uint64_t EmptyState_240;
    std::uint64_t EmptyState_248;
    std::uint64_t EmptyState_250;
    std::uint8_t Pad_258[0x8];
    std::uint64_t EmptyState_260;
    std::uint64_t EmptyState_268;
    std::uint64_t EmptyState_270;
    std::uint8_t Pad_278[0x8];
    std::uint64_t EmptyState_280;
    std::uint64_t EmptyState_288;
    std::uint64_t EmptyState_290;
    std::uint8_t Pad_298[0x8];
    std::uint64_t EmptyState_2a0;
    std::uint64_t EmptyState_2a8;
    std::uint64_t EmptyState_2b0;
    std::uint8_t Pad_2b8[0x8];
    std::uint64_t EmptyState_2c0;
    std::uint64_t EmptyState_2c8;
    std::uint64_t EmptyState_2d0;
    std::uint8_t Pad_2d8[0x8];
    std::uint64_t EmptyState_2e0;
    std::uint64_t EmptyState_2e8;
    std::uint64_t EmptyState_2f0;
};
static_assert(offsetof(AutoResolveKS, VTable)==0);
static_assert(offsetof(AutoResolveKS, EmptyState_008)==0x8);
static_assert(offsetof(AutoResolveKS, EmptyState_020)==0x20);
static_assert(offsetof(AutoResolveKS, EmptyState_028)==0x28);
static_assert(offsetof(AutoResolveKS, EmptyState_00a)==0xa);
static_assert(offsetof(AutoResolveKS, InvalidIndex_014)==0x14);
static_assert(offsetof(AutoResolveKS, EmptyState_060)==0x60);
static_assert(offsetof(AutoResolveKS, EmptyState_068)==0x68);
static_assert(offsetof(AutoResolveKS, EmptyState_070)==0x70);
static_assert(offsetof(AutoResolveKS, EmptyState_078)==0x78);
static_assert(offsetof(AutoResolveKS, InvalidIndex_080)==0x80);
static_assert(offsetof(AutoResolveKS, EmptyState_084)==0x84);
static_assert(offsetof(AutoResolveKS, EmptyState_090)==0x90);
static_assert(offsetof(AutoResolveKS, EmptyState_098)==0x98);
static_assert(offsetof(AutoResolveKS, EmptyState_0a0)==0xa0);
static_assert(offsetof(AutoResolveKS, EmptyState_0a8)==0xa8);
static_assert(offsetof(AutoResolveKS, EmptyState_0b0)==0xb0);
static_assert(offsetof(AutoResolveKS, EmptyState_0b8)==0xb8);
static_assert(offsetof(AutoResolveKS, EmptyState_0c0)==0xc0);
static_assert(offsetof(AutoResolveKS, EmptyState_0c8)==0xc8);
static_assert(offsetof(AutoResolveKS, EmptyState_0d0)==0xd0);
static_assert(offsetof(AutoResolveKS, EmptyState_0d8)==0xd8);
static_assert(offsetof(AutoResolveKS, EmptyState_0e0)==0xe0);
static_assert(offsetof(AutoResolveKS, EmptyState_0e8)==0xe8);
static_assert(offsetof(AutoResolveKS, EmptyState_0f0)==0xf0);
static_assert(offsetof(AutoResolveKS, EmptyState_0f8)==0xf8);
static_assert(offsetof(AutoResolveKS, EmptyState_100)==0x100);
static_assert(offsetof(AutoResolveKS, EmptyState_108)==0x108);
static_assert(offsetof(AutoResolveKS, EmptyState_110)==0x110);
static_assert(offsetof(AutoResolveKS, EmptyState_118)==0x118);
static_assert(offsetof(AutoResolveKS, EmptyState_120)==0x120);
static_assert(offsetof(AutoResolveKS, EmptyState_128)==0x128);
static_assert(offsetof(AutoResolveKS, EmptyState_130)==0x130);
static_assert(offsetof(AutoResolveKS, InvalidIndex_138)==0x138);
static_assert(offsetof(AutoResolveKS, EmptyState_13c)==0x13c);
static_assert(offsetof(AutoResolveKS, EmptyState_148)==0x148);
static_assert(offsetof(AutoResolveKS, EmptyState_150)==0x150);
static_assert(offsetof(AutoResolveKS, EmptyState_158)==0x158);
static_assert(offsetof(AutoResolveKS, EmptyState_160)==0x160);
static_assert(offsetof(AutoResolveKS, EmptyState_168)==0x168);
static_assert(offsetof(AutoResolveKS, EmptyState_170)==0x170);
static_assert(offsetof(AutoResolveKS, EmptyState_178)==0x178);
static_assert(offsetof(AutoResolveKS, EmptyState_180)==0x180);
static_assert(offsetof(AutoResolveKS, EmptyState_188)==0x188);
static_assert(offsetof(AutoResolveKS, EmptyState_190)==0x190);
static_assert(offsetof(AutoResolveKS, EmptyState_198)==0x198);
static_assert(offsetof(AutoResolveKS, EmptyState_1a0)==0x1a0);
static_assert(offsetof(AutoResolveKS, EmptyState_1a8)==0x1a8);
static_assert(offsetof(AutoResolveKS, EmptyState_1b0)==0x1b0);
static_assert(offsetof(AutoResolveKS, EmptyState_1b8)==0x1b8);
static_assert(offsetof(AutoResolveKS, EmptyState_1c0)==0x1c0);
static_assert(offsetof(AutoResolveKS, EmptyState_1c8)==0x1c8);
static_assert(offsetof(AutoResolveKS, EmptyState_1d0)==0x1d0);
static_assert(offsetof(AutoResolveKS, EmptyState_1d8)==0x1d8);
static_assert(offsetof(AutoResolveKS, EmptyState_1e0)==0x1e0);
static_assert(offsetof(AutoResolveKS, EmptyState_1e8)==0x1e8);
static_assert(offsetof(AutoResolveKS, InvalidIndex_1f0)==0x1f0);
static_assert(offsetof(AutoResolveKS, EmptyState_200)==0x200);
static_assert(offsetof(AutoResolveKS, EmptyState_208)==0x208);
static_assert(offsetof(AutoResolveKS, EmptyState_210)==0x210);
static_assert(offsetof(AutoResolveKS, EmptyState_220)==0x220);
static_assert(offsetof(AutoResolveKS, EmptyState_228)==0x228);
static_assert(offsetof(AutoResolveKS, EmptyState_230)==0x230);
static_assert(offsetof(AutoResolveKS, EmptyState_240)==0x240);
static_assert(offsetof(AutoResolveKS, EmptyState_248)==0x248);
static_assert(offsetof(AutoResolveKS, EmptyState_250)==0x250);
static_assert(offsetof(AutoResolveKS, EmptyState_260)==0x260);
static_assert(offsetof(AutoResolveKS, EmptyState_268)==0x268);
static_assert(offsetof(AutoResolveKS, EmptyState_270)==0x270);
static_assert(offsetof(AutoResolveKS, EmptyState_280)==0x280);
static_assert(offsetof(AutoResolveKS, EmptyState_288)==0x288);
static_assert(offsetof(AutoResolveKS, EmptyState_290)==0x290);
static_assert(offsetof(AutoResolveKS, EmptyState_2a0)==0x2a0);
static_assert(offsetof(AutoResolveKS, EmptyState_2a8)==0x2a8);
static_assert(offsetof(AutoResolveKS, EmptyState_2b0)==0x2b0);
static_assert(offsetof(AutoResolveKS, EmptyState_2c0)==0x2c0);
static_assert(offsetof(AutoResolveKS, EmptyState_2c8)==0x2c8);
static_assert(offsetof(AutoResolveKS, EmptyState_2d0)==0x2d0);
static_assert(offsetof(AutoResolveKS, EmptyState_2e0)==0x2e0);
static_assert(offsetof(AutoResolveKS, EmptyState_2e8)==0x2e8);
static_assert(offsetof(AutoResolveKS, EmptyState_2f0)==0x2f0);
} // namespace
namespace leaf {
void* Construct_Auto_Resolve_KS(void* object) {
    auto* self=static_cast<AutoResolveKS*>(object);
    self->EmptyState_008=0;
    engine::simulation::Install_Auto_Resolve_Table(self);
    self->EmptyState_020=0;
    self->EmptyState_028=0;
    self->EmptyState_00a=0;
    self->InvalidIndex_014=0xffffffffu;
    self->EmptyState_060=0;
    self->EmptyState_068=0;
    self->EmptyState_070=0;
    self->EmptyState_078=0;
    self->InvalidIndex_080=0xffffffffu;
    self->EmptyState_084[0]=0; self->EmptyState_084[1]=0;
    self->EmptyState_090=0;
    self->EmptyState_098=0;
    self->EmptyState_0a0=0;
    self->EmptyState_0a8=0;
    self->EmptyState_0b0=0;
    self->EmptyState_0b8=0;
    self->EmptyState_0c0=0;
    self->EmptyState_0c8=0;
    self->EmptyState_0d0=0;
    self->EmptyState_0d8=0;
    self->EmptyState_0e0=0;
    self->EmptyState_0e8=0;
    self->EmptyState_0f0=0;
    self->EmptyState_0f8=0;
    self->EmptyState_100=0;
    self->EmptyState_108=0;
    self->EmptyState_110=0;
    self->EmptyState_118=0;
    self->EmptyState_120=0;
    self->EmptyState_128=0;
    self->EmptyState_130=0;
    self->InvalidIndex_138=0xffffffffu;
    self->EmptyState_13c[0]=0; self->EmptyState_13c[1]=0;
    self->EmptyState_148=0;
    self->EmptyState_150=0;
    self->EmptyState_158=0;
    self->EmptyState_160=0;
    self->EmptyState_168=0;
    self->EmptyState_170=0;
    self->EmptyState_178=0;
    self->EmptyState_180=0;
    self->EmptyState_188=0;
    self->EmptyState_190=0;
    self->EmptyState_198=0;
    self->EmptyState_1a0=0;
    self->EmptyState_1a8=0;
    self->EmptyState_1b0=0;
    self->EmptyState_1b8=0;
    self->EmptyState_1c0=0;
    self->EmptyState_1c8=0;
    self->EmptyState_1d0=0;
    self->EmptyState_1d8=0;
    self->EmptyState_1e0=0;
    self->EmptyState_1e8=0;
    self->InvalidIndex_1f0=0xffffffffu;
    self->EmptyState_200=0;
    self->EmptyState_208=0;
    self->EmptyState_210=0;
    self->EmptyState_220=0;
    self->EmptyState_228=0;
    self->EmptyState_230=0;
    self->EmptyState_240=0;
    self->EmptyState_248=0;
    self->EmptyState_250=0;
    self->EmptyState_260=0;
    self->EmptyState_268=0;
    self->EmptyState_270=0;
    self->EmptyState_280=0;
    self->EmptyState_288=0;
    self->EmptyState_290=0;
    self->EmptyState_2a0=0;
    self->EmptyState_2a8=0;
    self->EmptyState_2b0=0;
    self->EmptyState_2c0=0;
    self->EmptyState_2c8=0;
    self->EmptyState_2d0=0;
    self->EmptyState_2e0=0;
    self->EmptyState_2e8=0;
    self->EmptyState_2f0=0;
    return self;
}
REIMPL_REPLACE(0x140490de0, leaf::Construct_Auto_Resolve_KS);

namespace {
std::uint32_t Make_Offset_Key_KS(KeyOwnerKS* self, float* position, float x, float y, float z,
                        std::uint8_t polar, void* object, std::uint8_t flag,
                        std::uint8_t attached, bool rotation) {
    foundation::free_dynamic_vector_storage(rotation ? static_cast<void*>(&self->RotationKeys) : static_cast<void*>(&self->PositionKeys));
    float offset[3]={x,y,z};
    if (polar) {
        float vector[3]={0.0f,-x,0.0f};
        // pi, 2 and 360 from .rdata 8007dc, 8007d4 and 8007f4.
        const float factor=(3.1415927410125732f*2.0f)/360.0f;
        leaf::Rotate_Float_Pair_By_Angle_KS_Entry(vector,factor*(-y));
        leaf::Rotate_Vec2_By_Angle_KS_Entry(vector,factor*z);
        offset[0]=vector[0]; offset[1]=vector[1]; offset[2]=vector[2];
    }
    // Read all three inputs before writing any output (including aliased position).
    const float px=offset[0]+position[0];
    const float py=offset[1]+position[1];
    const float pz=offset[2]+position[2];
    position[0]=px; position[1]=py; position[2]=pz;
    OffsetKeyKS key;
    key.Position[0]=px; key.Position[1]=py; key.Position[2]=pz;
    key.Tangent[0]=0.0f; key.Tangent[1]=0.0f; key.Tangent[2]=0.0f;
    key.Offset[0]=offset[0]; key.Offset[1]=offset[1]; key.Offset[2]=offset[2];
    key.Time=self->Time; key.Mode=2;
    key.ObjectId=object ? static_cast<ObjectKS*>(object)->Id : 0xffffffffu;
    key.AnchorId=-1; key.State=0;
    key.Blend=0.5f; // .rdata 0x140875c50 (position), 0x1408007c0 (rotation).
    key.Extra[0]=0; key.Extra[1]=0; key.Extra[2]=0; key.Extra[3]=0;
    key.Duration=300; key.Enabled=0;
    key.InvertedFlag=flag^1;
    key.Attached=object ? attached : 0;
    float* anchor=rotation ? self->Rotation : self->Position;
    anchor[0]=px; anchor[1]=position[1]; anchor[2]=position[2];
    if (rotation) return leaf::Insert_Rotation_Key(self,&key);
    return leaf::Insert_Position_Key(self,&key);
}
}
std::uintptr_t Add_Position_Offset_Key_KS(void* self, float* position, float x, float y, float z,
    std::uint8_t polar, void* object, std::uint8_t flag, std::uint8_t attached) {
    // Inactive path leaves the entry RSP in RAX (mov rax,rsp at entry).
    if (!static_cast<KeyOwnerKS*>(self)->Active) return reinterpret_cast<std::uintptr_t>(_AddressOfReturnAddress());
    return Make_Offset_Key_KS(static_cast<KeyOwnerKS*>(self),position,x,y,z,polar,object,flag,attached,false);
}
REIMPL_REPLACE(0x1404ab160, leaf::Add_Position_Offset_Key_KS);
std::uintptr_t Add_Rotation_Offset_Key_KS(void* self, float* position, float x, float y, float z,
    std::uint8_t polar, void* object, std::uint8_t flag, std::uint8_t attached) {
    if (!static_cast<KeyOwnerKS*>(self)->Active) return reinterpret_cast<std::uintptr_t>(_AddressOfReturnAddress());
    return Make_Offset_Key_KS(static_cast<KeyOwnerKS*>(self),position,x,y,z,polar,object,flag,attached,true);
}
REIMPL_REPLACE(0x1404ab350, leaf::Add_Rotation_Offset_Key_KS);
void Destroy_Nested_Name_Map_KS(void* object) {
    auto* self=static_cast<NameMapKS*>(object);
    // This instantiation measures the used bucket span, rather than capacity.
    const auto bucket_bytes=(reinterpret_cast<std::uintptr_t>(self->Buckets.Last)-reinterpret_cast<std::uintptr_t>(self->Buckets.First))&~std::uint64_t{7};
    game_stl::Deallocate_Bytes(self->Buckets.First,bucket_bytes);
    self->Buckets.First=nullptr; self->Buckets.Last=nullptr; self->Buckets.End=nullptr;
    self->Head->Prev->Next=nullptr;
    auto* node=self->Head->Next;
    while (node) {
        auto* next=node->Next;
        const auto bytes=(reinterpret_cast<std::uintptr_t>(node->InnerBuckets.Last)-reinterpret_cast<std::uintptr_t>(node->InnerBuckets.First))&~std::uint64_t{7};
        game_stl::Deallocate_Bytes(node->InnerBuckets.First,bytes);
        node->InnerBuckets.First=nullptr; node->InnerBuckets.Last=nullptr; node->InnerBuckets.End=nullptr;
        node->InnerHead->Prev->Next=nullptr;
        auto* inner=node->InnerHead->Next;
        while (inner) { auto* following=inner->Next; game_stl::Game_Delete(inner,0x20); inner=following; }
        game_stl::Game_Delete(node->InnerHead,0x20);
        game_stl::Tidy(&node->Name);
        game_stl::Game_Delete(node,0x70);
        node=next;
    }
    game_stl::Game_Delete(self->Head,0x70);
}
REIMPL_REPLACE(0x1404b12f0, leaf::Destroy_Nested_Name_Map_KS);
void* Combine_Pointer_Vectors_KS(void* object, void* output) {
    auto* self=static_cast<PointerPairOwnerKS*>(object);
    auto* out=static_cast<DynamicVectorClass<void*>*>(output);
    Copy_Pointer_Vector_BS(out,&self->First);
    auto* source=&self->Second;
    if (out!=source) {
        Resize_Pointer_Vector_BV(out,static_cast<std::uint32_t>(source->ActiveCount)+static_cast<std::uint32_t>(out->ActiveCount),0,1);
        for (std::int32_t i=0; i<source->ActiveCount; ++i) {
            void** elements=source->Vector;
            const std::int32_t capacity=out->VectorMax;
            if (out->ActiveCount>=capacity)
                Resize_Pointer_Vector_BV(out,static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>(std::max(capacity/10,10)),0,1);
            out->Vector[out->ActiveCount]=elements[i];
            ++out->ActiveCount;
        }
    }
    return out;
}
REIMPL_REPLACE(0x1404b81e0, leaf::Combine_Pointer_Vectors_KS);
void* Initialize_Transmission_Resources_KS(void* object) {
    auto* self=static_cast<TransmissionKS*>(object);
    self->SharedA=engine::config::Game_Constants_Field<void,0x600>();
    self->SharedB=engine::config::Game_Constants_Field<void,0x680>();
    auto* current=static_cast<FactionOwnerKS*>(Current_Pointer(::players::Primary_Field<void>()));
    void* faction=current->Faction;
    game_stl::String name;
    name.Pointer=nullptr; name.Size=5; name.Capacity=15;
    std::memcpy(name.Buffer,"Rebel",5);
    name.Buffer[5]=0;
    const bool rebel=faction==Find_Named_Element_Entry((&engine::factions::Primary()),&name);
    if (name.Capacity>=16) game_stl::Deallocate_Bytes(name.Pointer,name.Capacity+1);
    self->FactionA=engine::config::Game_Constants_Offset<void>(rebel ? 0x620 : 0x638);
    self->FactionB=engine::config::Game_Constants_Offset<void>(rebel ? 0x650 : 0x668);
    self->FactionC=engine::config::Game_Constants_Offset<ResourceTableKS>(rebel ? 0x698 : 0x6b0);
    self->FactionD=engine::config::Game_Constants_Offset<void>(rebel ? 0x6c8 : 0x6e0);
    self->Format=rebel ? Rebel_Format : Empire_Format;
    self->Portrait=rebel ? Rebel_Portrait : Empire_Portrait;
    self->Text=rebel ? Rebel_Text : Empire_Text;
    self->Intro=rebel ? Rebel_Intro : Empire_Intro;
    self->Outro=rebel ? Rebel_Outro : Empire_Outro;
    if (self->Buffer) game_stl::Game_Delete(self->Buffer,1);
    self->Buffer=game_stl::Game_New(static_cast<std::int64_t>(self->FactionC->Count));
    return foundation::Fill_Bytes(self->Buffer,0,static_cast<std::int64_t>(self->FactionC->Count));
}
REIMPL_REPLACE(0x1404c0420, leaf::Initialize_Transmission_Resources_KS);
void* Delete_Registered_Pointer_Array_KS(void* object, std::uint32_t flags) {
    return foundation::Delete_Name_Reference_Array(object,flags);
}
REIMPL_REPLACE(0x1404c4a60, leaf::Delete_Registered_Pointer_Array_KS);
void* Find_Composite_Bucket_Position_KS(void* object, void* output, const void* input, std::uint64_t hash) {
    auto* self=static_cast<CompositeMapKS*>(object);
    auto* out=static_cast<BucketResultKS*>(output);
    auto* key=static_cast<const CompositeKeyKS*>(input);
    auto* bucket=&self->Buckets[self->Mask&hash];
    auto* node=bucket->Last;
    if (node==self->Head) { out->Position=node; out->Found=nullptr; return out; }
    auto* first=bucket->First;
    const auto value=key->Key;
    while (true) {
        if (value>=node->Key.Key) {
            if (value>node->Key.Key) { out->Position=node->Next; break; }
            if (!(String_Less_Skip_First_IY(&self->ComparatorState,const_cast<game_stl::String*>(&key->Name),&node->Key.Name)&0xff)) {
                const auto less=String_Less_Skip_First_IY(&self->ComparatorState,&node->Key.Name,const_cast<game_stl::String*>(&key->Name));
                out->Position=node->Next;
                out->Found=(less&0xff) ? nullptr : node;
                return out;
            }
        }
        if (node==first) { out->Position=node; break; }
        node=node->Prev;
    }
    out->Found=nullptr;
    return out;
}
REIMPL_REPLACE(0x1404d9fc0, leaf::Find_Composite_Bucket_Position_KS);
bool Find_Global_Name_Int_Value_KS(void* name, std::uint32_t key, std::uint64_t* out) {
    auto* self=reinterpret_cast<GlobalNameMapKS*>(&engine::ai::Hint_Sets());
    const auto hash=Name_Hash_Schrage(reinterpret_cast<std::uint64_t>(self),static_cast<const std::string*>(name));
    auto* bucket=&self->Buckets[static_cast<std::uint64_t>(hash)&self->Mask];
    auto* node=bucket->Last;
    if (node==self->Head) return false;
    auto* first=bucket->First;
    while (String_Less_Skip_First_IY(self,name,&node->Name)&0xff) {
        if (node==first) return false;
        node=node->Prev;
    }
    if ((String_Less_Skip_First_IY(self,&node->Name,name)&0xff) || !node || node==self->Head) return false;
    auto* values=&node->Values;
    auto* inner_bucket=&values->Buckets[Int_Hash_KS(key)&values->Mask];
    auto* inner=inner_bucket->Last;
    if (inner==values->Head) return false;
    const auto signed_key=static_cast<std::int32_t>(key);
    while (inner->Key>signed_key) {
        if (inner==inner_bucket->First) return false;
        inner=inner->Prev;
    }
    if (inner->Key<signed_key || !inner || inner==values->Head) return false;
    *out=inner->Value;
    return true;
}
REIMPL_REPLACE(0x1404dd6d0, leaf::Find_Global_Name_Int_Value_KS);
void* Find_Referenced_List_Member_KS(void* owner, void* object, void* value) {
    if (!object || !value) return nullptr;
    auto* self=static_cast<ListLookupOwnerKS*>(owner);
    const auto key=static_cast<ObjectKS*>(object)->Id;
    auto* bucket=&self->Buckets[Int_Hash_KS(key)&self->Mask];
    auto* node=bucket->Last;
    if (node==self->Head) return nullptr;
    const auto signed_key=static_cast<std::int32_t>(key);
    while (node->Key>signed_key) {
        if (node==bucket->First) return nullptr;
        node=node->Prev;
    }
    if (node->Key<signed_key || !node || node==self->Head) return nullptr;
    auto* ids=&node->Ids;
    std::uint32_t i=0;
    if (ids->Last-ids->First==0) return nullptr;
    do {
        void* candidate=Find_Int_Keyed_Value_JM(owner,ids->First[i]);
        if (candidate && Qword_List_Contains_Entry(candidate,reinterpret_cast<std::uint64_t>(value))) return candidate;
        ++i;
    } while (static_cast<std::uint64_t>(i)<static_cast<std::uint64_t>(ids->Last-ids->First));
    return nullptr;
}
REIMPL_REPLACE(0x140508f00, leaf::Find_Referenced_List_Member_KS);
void* Build_Uppercase_Name_Index_KS(void* /*unused*/, const void* input, std::int32_t bytes) {
    const auto count=static_cast<std::int64_t>(static_cast<std::int32_t>(static_cast<std::uint64_t>(static_cast<std::int64_t>(bytes))>>5));
    const auto unsigned_count=static_cast<std::uint64_t>(count);
    const std::uint64_t allocation=unsigned_count>UINT64_MAX/8 ? UINT64_MAX : unsigned_count*8;
    auto* index=static_cast<NameIndexKS*>(foundation::Allocate(allocation));
    if (index) {
        for (std::uint64_t i=0; i<unsigned_count; ++i) { index[i].Hash=0; index[i].Index=0; }
    }
    auto* records=static_cast<const NameInputKS*>(input);
    char buffer[256];
    for (std::int64_t i=0; i<count; ++i) {
        index[i].Index=static_cast<std::uint32_t>(i);
        // Original copies without a bound, including the NUL terminator.
        const char* source=records[i].Name;
        char* destination=buffer;
        do { *destination++=*source; } while (*source++);
        foundation::Uppercase(buffer);
        const auto length=static_cast<std::uint32_t>(std::strlen(buffer));
        index[i].Hash=crc32_bytes_Entry(buffer,length,0);
    }
    std::qsort(index,static_cast<std::size_t>(unsigned_count),8,foundation::Compare_Property_Hashes);
    return index;
}
REIMPL_REPLACE(0x140517860, leaf::Build_Uppercase_Name_Index_KS);
void Sift_Float_Record_Heap_KS(void* data, std::int64_t hole, std::uint64_t count, const void* input) {
    auto* records=static_cast<HeapRecordKS*>(data);
    const auto* value=static_cast<const HeapRecordKS*>(input);
    const auto top=hole;
    auto child=hole;
    const auto midpoint=static_cast<std::int64_t>(count-1)>>1;
    while (child<midpoint) {
        const auto left=child*2+1;
        const auto right=left+1;
        // COMISS sets CF and ZF for unordered as well as <=.
        child=left+(!(records[right].Tail.Key>records[left].Tail.Key) ? 1 : 0);
        Copy_Heap_Record_KS(&records[hole],&records[child]);
        hole=child;
    }
    if (child==midpoint && !(count&1)) {
        Copy_Heap_Record_KS(&records[hole],&records[count-1]);
        hole=static_cast<std::int64_t>(count-1);
    }
    while (top<hole) {
        const auto parent=(hole-1)>>1;
        if (!(records[parent].Tail.Key>value->Tail.Key)) break;
        Copy_Heap_Record_KS(&records[hole],&records[parent]);
        hole=parent;
    }
    Copy_Heap_Record_KS(&records[hole],value);
}
REIMPL_REPLACE(0x140520600, leaf::Sift_Float_Record_Heap_KS);
// Native sound-definition destruction is in game/audio/sfx_definition.cpp.
std::uint32_t Collect_Eligible_World_Objects_KS(void* object) {
    auto* self=static_cast<CollectorKS*>(object);
    self->Objects.ActiveCount=0;
    auto* world=(*engine::modes::Manager_Field<WorldOwnerKS*,0x38>())->World;
    auto* sentinel=&world->Objects;
    auto* link=sentinel->Next;
    if (link==sentinel) return 0;
    do {
        ObjectKS* candidate=link->EmbeddedObjectLink ? reinterpret_cast<ObjectKS*>(link->EmbeddedObjectLink-offsetof(ObjectKS,WorldLink)) : nullptr;
        // COMISS 0,eligibility; JAE skips ordered <=0 but admits unordered.
        if (candidate && !(0.0f>=candidate->Type->Eligibility) && Relate_Flag_Owner_Pair_Entry(candidate,self->OwnerId,0)) {
            const std::int32_t capacity=self->Objects.VectorMax;
            if (self->Objects.ActiveCount>=capacity)
                Resize_Pointer_Vector_BV(&self->Objects,static_cast<std::uint32_t>(capacity)+static_cast<std::uint32_t>(std::max(capacity/10,10)),0,1);
            self->Objects.Vector[self->Objects.ActiveCount]=candidate;
            ++self->Objects.ActiveCount;
        }
        link=link->Next;
    } while (link!=sentinel);
    return static_cast<std::uint32_t>(self->Objects.ActiveCount);
}
REIMPL_REPLACE(0x140534c60, leaf::Collect_Eligible_World_Objects_KS);
bool Parse_Child_Properties_KS(void* self, void* cursor) {
    auto& doc=*static_cast<engine_xml::Document*>(cursor);auto* parent=doc.Selected;
    struct Restore{engine_xml::Document& Doc;engine_xml::Node* Parent;~Restore(){Doc.Selected=Parent;}} restore{doc,parent};
    if(static_cast<std::int32_t>(engine_xml::Enter(cursor))<0)return false;
    do{std::string name,value;
      if(static_cast<std::int32_t>(engine_xml::Name(cursor,&name))>=0&&static_cast<std::int32_t>(engine_xml::Text(cursor,&value))>=0){
       auto* indexes=static_cast<void**>(foundation::Property_Indexes());
       leaf::Parse_Named_Property(indexes,&name,&value,self,foundation::Property_Tables()[73].Data,indexes[73],6,cursor,false);
      }
    }while(!engine_xml::Next(cursor));return true;
}
REIMPL_REPLACE(0x14054de00, leaf::Parse_Child_Properties_KS);
} // namespace leaf

namespace engine::story {
namespace {
struct Random_Vector_Table {void*(*Delete)(void*,std::uint32_t);};
void* Delete_Random_Vector(void*,std::uint32_t);
const Random_Vector_Table Random_Vector_VTable{Delete_Random_Vector};
void Clear_Random_Vector(void* raw) noexcept {
    auto& vector=*static_cast<DynamicVectorClass<void*>*>(raw);
    vector.VTable=const_cast<Random_Vector_Table*>(&Random_Vector_VTable);
    if(vector.Vector){
        if(vector.IsAllocated)HeapFree(GetProcessHeap(),0,vector.Vector);
        else foundation::Deallocate(vector.Vector);
        vector.VectorMax=0;vector.Vector=nullptr;vector.ActiveCount=0;
    }
}
void* Delete_Random_Vector(void* raw,std::uint32_t flags){
    if(flags&2){
        auto* cookie=reinterpret_cast<std::uint64_t*>(raw)-1;
        const auto count=*cookie;auto* end=static_cast<unsigned char*>(raw)+count*0x18;
        for(auto remaining=count;remaining;--remaining){end-=0x18;Clear_Random_Vector(end);}
        if(flags&1)foundation::Deallocate_Sized(cookie,count*0x18+8);
        return cookie;
    }
    Clear_Random_Vector(raw);if(flags&1)foundation::Deallocate_Sized(raw,0x18);return raw;
}
struct Random_Plot_Owner {
    Random_Plot_State Value{};
    Random_Plot_Owner(){Construct_Random_Plot_State(&Value);}
    ~Random_Plot_Owner(){Destroy_Random_Plot_State(&Value);}
};
}
void* Construct_Random_Plot_State(void* raw){
    auto& state=*static_cast<Random_Plot_State*>(raw);state=Random_Plot_State{};
    for(auto* vector:{&state.Owned,&state.Enemies,&state.OwnedPlanets,&state.EnemyPlanets})vector->VTable=const_cast<Random_Vector_Table*>(&Random_Vector_VTable);
    game_stl::Construct_Empty(&state.Script);return raw;
}
void Destroy_Random_Plot_State(void* raw) noexcept {
    auto& state=*static_cast<Random_Plot_State*>(raw);game_stl::Tidy(&state.Script);
    Clear_Random_Vector(&state.EnemyPlanets);Clear_Random_Vector(&state.OwnedPlanets);
    Clear_Random_Vector(&state.Enemies);Clear_Random_Vector(&state.Owned);
}
Random_Plot_State& Random_Plot_Generator(){static Random_Plot_Owner owner;return owner.Value;}
}
