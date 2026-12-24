#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include "game/foundation/named_reference_registry.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include "game/foundation/string_case.hpp"
#include "game/leaf/leaf_bv/leaf_api_bv.hpp"
#include "game/leaf/leaf_kc/leaf_api_kc.hpp"
#include "game/leaf/leaf_jc/leaf_api_jc.hpp"
#include "game/leaf/leaf_api.hpp"
#include "core/hook.hpp"
#include "game/foundation/memory.hpp"
namespace {
// Speech borrowers outlive the pending resolution vector. A large mod can
// destroy hundreds of thousands of them in allocation order. Keep the list
// for invalidation, but locate a borrower by address instead of scanning it.
struct LiveNode {
    LiveNode* Next;
    LiveNode** PreviousLink;
    LiveNode* BucketNext;
    foundation::Named_Reference* Reference;
};
LiveNode* live_speech = nullptr;
LiveNode*& Speech_Bucket(foundation::Named_Reference* reference) noexcept {
    // Fixed, non-owning heads need neither a late allocation nor a CRT destructor.
    static LiveNode* buckets[16384]{};
    const auto key = reinterpret_cast<std::uintptr_t>(reference) >> 3;
    return buckets[(key * 0x9e3779b97f4a7c15ULL) >> 50];
}
void Link_Speech(LiveNode* node, foundation::Named_Reference* reference) noexcept {
    auto& bucket = Speech_Bucket(reference);
    *node = {live_speech, &live_speech, bucket, reference};
    if (live_speech) live_speech->PreviousLink = &node->Next;
    live_speech = bucket = node;
}
void Unlink_Speech(foundation::Named_Reference* reference) noexcept {
    auto** link = &Speech_Bucket(reference);
    while (*link && (*link)->Reference != reference) link = &(*link)->BucketNext;
    if (!*link) return;
    auto* node = *link;
    *link = node->BucketNext;
    *node->PreviousLink = node->Next;
    if (node->Next) node->Next->PreviousLink = node->PreviousLink;
    foundation::Deallocate(node);
}
struct Registry {
    foundation::OwnedTrivialVector<foundation::Named_Reference*> References;
    bool Initialized=false;
};
Registry& State(foundation::Named_Reference_Kind kind) {
    static Registry speech,faction;
    return kind==foundation::Named_Reference_Kind::Speech?speech:faction;
}
void Prepare_Empty(Registry& state) {
    // Matches the original lazy guard transition, including its unsupported
    // copy-before-initialization boundary: it does not reclaim previous storage.
    state.References.Vector=nullptr;state.References.ActiveCount=0;
    state.References.VectorMax=0;state.References.IsAllocated=-1;
}
void Initialize(foundation::Named_Reference_Kind kind,int capacity) {
    auto& state=State(kind);
    if(!state.Initialized) {
        Prepare_Empty(state);
        state.References.Vector=static_cast<foundation::Named_Reference**>(HeapAlloc(GetProcessHeap(),0,static_cast<SIZE_T>(capacity)*8));
        state.References.VectorMax=capacity;state.Initialized=true;
    }
    // The native registry owner supplies exit cleanup instead of accumulating
    // executable atexit hooks on every repeated explicit initializer call.
}
}
namespace foundation {
DynamicVectorClass<Named_Reference*>* Named_References(Named_Reference_Kind kind) {
    return State(kind).References.Storage();
}
void Initialize_Speech_References(){Initialize(Named_Reference_Kind::Speech,6500);}
void Initialize_Faction_References(){Initialize(Named_Reference_Kind::Faction,2000);}
void Invalidate_Live_Speech_References(void* event) noexcept {for(auto* n=live_speech;n;n=n->Next)if(n->Reference->Value==event)n->Reference->Value=nullptr;}
void Clear_Speech_References(){State(Named_Reference_Kind::Speech).References.Clear();}
void Clear_Faction_References(){State(Named_Reference_Kind::Faction).References.Clear();}
REIMPL_REPLACE(0x140019d30,foundation::Initialize_Speech_References);
REIMPL_REPLACE(0x140019b80,foundation::Initialize_Faction_References);
REIMPL_REPLACE(0x1404c5080,foundation::Clear_Speech_References);
REIMPL_REPLACE(0x1404c4f60,foundation::Clear_Faction_References);
REIMPL_REPLACE(0x1407f3630,foundation::Clear_Speech_References);
REIMPL_REPLACE(0x1407f34e0,foundation::Clear_Faction_References);
void* Construct_Named_Reference(void* storage,Named_Reference_Kind kind) {
    auto* reference=static_cast<Named_Reference*>(storage);
    reference->Name.Pointer=nullptr;reference->Name.Size=0;reference->Name.Capacity=15;reference->Value=nullptr;
    auto& state=State(kind);
    if(!state.Initialized){state.Initialized=true;Prepare_Empty(state);}
    if(kind==Named_Reference_Kind::Speech){
        auto* node=static_cast<LiveNode*>(Allocate(sizeof(LiveNode)));
        try{state.References.Append(reference);}catch(...){Deallocate(node);throw;}
        Link_Speech(node,reference);
    }else state.References.Append(reference);
    return storage;
}
void* Copy_Speech_Reference(void* storage,const void* source) {
    auto* reference=static_cast<Named_Reference*>(storage);
    const auto* original=static_cast<const Named_Reference*>(source);
    game_stl::Construct_Empty(&reference->Name);reference->Value=original->Value;
    LiveNode* node=nullptr;auto& state=State(Named_Reference_Kind::Speech);
    try {leaf::Copy_String_Construct(&reference->Name,&original->Name);node=static_cast<LiveNode*>(Allocate(sizeof(LiveNode)));state.References.Append(reference);}
    catch(...){Deallocate(node);game_stl::Tidy(&reference->Name);throw;}
    Link_Speech(node,reference);return storage;
}
void Destroy_Named_Reference(void* storage,Named_Reference_Kind kind) {
    auto* reference=static_cast<Named_Reference*>(storage);auto* key=reference;
    if(kind==Named_Reference_Kind::Speech)Unlink_Speech(reference);
    leaf::Remove_First_Vector_Pointer_BV(Named_References(kind),&key);
    game_stl::Tidy(&reference->Name);
}
void Resolve_Named_References(Named_Reference_Kind kind,void* context,Named_Reference_Lookup lookup) {
    auto* references=Named_References(kind);const auto count=references->ActiveCount;
    for(int i=0;i<count;++i) {
        auto* reference=references->Vector[i];
        if(!reference->Name.Size)continue;
        if(Compare_Case_Insensitive(reference->Name.c_str(),"None")==0)reference->Value=nullptr;
        else reference->Value=lookup(context,reference->Name);
    }
}
void Resolve_Speech_References(void* manager) {
    Resolve_Named_References(Named_Reference_Kind::Speech,manager,[](void* database,const game_stl::String& name){return leaf::Find_Name_Value_Sentinel10(database,&name);});
}
void Resolve_Faction_References(void* manager) {
    Resolve_Named_References(Named_Reference_Kind::Faction,manager,[](void* database,const game_stl::String& name){return leaf::Find_Named_Element_Entry(database,const_cast<game_stl::String*>(&name));});
}
}
