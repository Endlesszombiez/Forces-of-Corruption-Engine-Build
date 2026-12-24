#include "identity_pair_loading.hpp"
#include "reference_fixups.hpp"
#include "reference_fixup_runtime.hpp"
#include "completion_callbacks.hpp"
#include "memory.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include <memory>
namespace foundation {
namespace {
void Destroy(void* context) noexcept{
    auto* state=static_cast<Deferred_Identity_Pairs*>(context);auto& pairs=state->Pairs;
    if(pairs.First){retire_reference_fixup_destinations(reinterpret_cast<std::uintptr_t>(pairs.First),pairs.capacity()*16);game_stl::Free_Storage(&pairs);}
    Deallocate_Sized(state,32);
}
void Apply(void* context){auto& state=*static_cast<Deferred_Identity_Pairs*>(context);
    for(std::int32_t i=0;i<static_cast<std::int32_t>(state.Pairs.size());++i){IdentityInsertResult result;Insert_Identity_Dword(state.Map,&result,state.Pairs.First+i);}
}
}
void cancel_identity_pairs_for_map(IdentityMap* target) noexcept{
    cancel_owned_completion_callbacks(Apply,[](const void* context,const void* key) noexcept{return static_cast<const Deferred_Identity_Pairs*>(context)->Map==key;},target);
}
void complete_identity_pairs(void* context){Apply(context);Destroy(context);}
bool load_identity_pairs(ChunkReaderClass* reader,IdentityMap* target,std::uint8_t legacy){
    if(!reader || !target)return false;
    clear_identity_map(target);
    std::unique_ptr<Deferred_Identity_Pairs,decltype(&Destroy)> state(static_cast<Deferred_Identity_Pairs*>(Allocate(32)),Destroy);
    *state={{},target};bool good=true;
    while(reader->Open_Chunk()){
        Saved_Identity_Pair record{};
        // Recovered loader ignores individual Read returns. Zero-initialized
        // identity/value keep partial reads deterministic; padding is opaque.
        while(reader->Open_Micro_Chunk()){
            const auto id=reader->Cur_Micro_Chunk_Id();
            if(id==1)reader->Read(&record.Identity,legacy?4:8,nullptr);
            else if(id==2)reader->Read(&record.Value,4,nullptr);
            reader->Close_Micro_Chunk();
        }
        if(good){auto& pairs=state->Pairs;if(pairs.Last==pairs.End)leaf::Insert_Words16_SW(&pairs,pairs.Last,&record);else *pairs.Last++=record;}
        good=reader->Close_Chunk()&&good;
    }
    if(!good)return false;
    auto* completion=append_owned_completion_callback(reference_fixup_mode(),Apply,state.get(),Destroy);
    auto* published=state.release();hold_owned_completion_publication(completion);
    try{for(std::int32_t i=0;i<static_cast<std::int32_t>(published->Pairs.size());++i){auto* pair=published->Pairs.First+i;enqueue_reference_fixup(reinterpret_cast<std::uintptr_t>(pair),pair->Identity,0,0);if(!owned_completion_pending(completion))break;}}
    catch(...){cancel_owned_completion_callback(completion);finish_owned_completion_publication(completion);throw;}
    return finish_owned_completion_publication(completion);
}
}
