#include "loading.hpp"
#include "attachment.hpp"
#include "generator.hpp"
#include "runtime.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/foundation/reference_fixups.hpp"
#include "game/foundation/completion_callbacks.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include <algorithm>
#include <cstring>
#include <stdexcept>
namespace engine::signals {
namespace {
template<class T>std::uint64_t Size(const game_stl::Vector<T>& v) noexcept{return v.First?static_cast<std::uint64_t>(v.Last-v.First):0;}
template<class T>std::uint64_t Capacity(const game_stl::Vector<T>& v) noexcept{return v.First?static_cast<std::uint64_t>(v.End-v.First):0;}
void Resize_Pointers(Pointer_Vector& values,std::uint64_t count){
    const auto size=Size(values);if(count<size)values.Last=count?values.First+count:values.First;
    else if(count>size){if(count>Capacity(values))Grow_Zero_Pointers(&values,count);else {std::memset(values.Last,0,(count-size)*8);values.Last=values.First+count;}}
}

}
void Grow_Zero_Pointers(void* self,std::uint64_t requested){
    auto& v=*static_cast<Pointer_Vector*>(self);constexpr std::uint64_t maximum=0x1fffffffffffffffULL;
    if(requested>maximum)throw std::length_error("Pointer vector size exceeded");
    const auto size=Size(v),old_capacity=Capacity(v);
    if(requested<size)throw std::length_error("Pointer vector growth below active size");
    if(old_capacity>maximum-(old_capacity>>1))throw std::bad_array_new_length();
    const auto capacity=(std::max)(requested,old_capacity+(old_capacity>>1));
    auto* fresh=static_cast<void**>(game_stl::Allocate_Bytes(capacity*8));
    const auto copied=foundation::reference_fixup_destinations_in_range(reinterpret_cast<std::uintptr_t>(v.First),old_capacity*8)?old_capacity:size;
    if(copied)std::memcpy(fresh,v.First,copied*8);
    // Newly activated slots retain original zero-fill behavior; pending slots
    // outside the new active range preserve their bytes for notifications.
    if(requested>size)std::memset(fresh+size,0,(requested-size)*8);
    foundation::relocate_reference_fixup_destinations(reinterpret_cast<std::uintptr_t>(v.First),old_capacity*8,reinterpret_cast<std::uintptr_t>(fresh));
    if(v.First)game_stl::Deallocate_Bytes(v.First,old_capacity*8);
    v={fresh,fresh+requested,fresh+capacity};
}
std::uint32_t Load_Deferred_Map(ChunkReaderClass& reader,Deferred_Map& map){
    std::uint8_t ok=1;
    while(reader.Open_Chunk()){
        if(reader.Cur_Chunk_Id()==3){
            std::int32_t count=0;ok &= static_cast<std::uint8_t>(reader.Read(&count,4,nullptr));
            for(std::int32_t i=0;i<count;++i){
                std::int32_t key;
                // A failed key read formerly fed an unwritten stack value to
                // insertion. Reject that record before consuming its identity.
                if(!reader.Read(&key,4,nullptr)){ok=0;break;}
                struct Pair{std::int32_t Key;std::uint32_t Padding;Pointer_Vector Values;} pair{key,0,{}};
                struct Result{Deferred_Node* Node;std::uint64_t Flag;} result;
                Insert_Deferred_Move(&map,&result,&pair);
                if(pair.Values.First)game_stl::Free_Storage(&pair.Values);
                std::int32_t amount=0;ok &= static_cast<std::uint8_t>(reader.Read(&amount,4,nullptr));
                Resize_Pointers(result.Node->Listeners,static_cast<std::uint64_t>(static_cast<std::int64_t>(amount)));
                for(std::int32_t j=0;j<amount;++j){
                    std::uint64_t saved=0;ok &= static_cast<std::uint8_t>(reader.Read(&saved,8,nullptr));
                    foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(result.Node->Listeners.First+j),saved,0,0);
                }
            }
        }
        reader.Close_Chunk();
    }
    return ok;
}
std::uint32_t Load_Dispatcher(ChunkReaderClass& reader,Dispatcher_Layout& owner){
    Destroy_Deferred_Range(owner.Deferred.First,owner.Deferred.Last);owner.Deferred.Last=owner.Deferred.First;
    foundation::retire_reference_fixup_destinations(reinterpret_cast<std::uintptr_t>(owner.Sources.First),Capacity(owner.Sources)*8);
    owner.Sources.Last=owner.Sources.First;
    auto* head=owner.Generators.sentinel;
    for(auto* node=head->next;node!=owner.Generators.sentinel;){void* generator=reinterpret_cast<void*>(node->key);node=node->next;if(generator)Clear_Generator(generator);}
    foundation::clear_identity_map(&owner.Generators);
    std::int32_t count=0;std::uint8_t success=1;
    while(reader.Open_Chunk()){
        const auto chunk=reader.Cur_Chunk_Id();
        if(chunk==0){
            while(reader.Open_Micro_Chunk()){if(reader.Cur_Micro_Chunk_Id()==3)reader.Read(&count,4,nullptr);reader.Close_Micro_Chunk();}
        }else if(chunk==2){
            foundation::enqueue_completion_callback(reinterpret_cast<void*>(&leaf::Restore_Signal_Listeners_TS),&owner);
            const auto requested=static_cast<std::uint64_t>(static_cast<std::int64_t>(count));
            Resize_Deferred_Vector(&owner.Deferred,requested);Resize_Pointers(owner.Sources,requested);
            std::int32_t index=0;
            while(reader.Open_Chunk()){
                const auto id=reader.Cur_Chunk_Id();
                if(id==4 || id==5){
                    if(index<0 || static_cast<std::uint64_t>(index)>=requested)throw std::out_of_range("Listener load exceeds declared generator count");
                    if(id==4){success &= static_cast<std::uint8_t>(Load_Deferred_Map(reader,owner.Deferred.First[index]));++index;}
                    else {std::uint64_t saved=0;success &= static_cast<std::uint8_t>(reader.Read(&saved,8,nullptr));std::memcpy(owner.Sources.First+index,&saved,8);
                        foundation::enqueue_reference_fixup(reinterpret_cast<std::uint64_t>(owner.Sources.First+index),saved,0,0);}
                }
                reader.Close_Chunk();
            }
        }
        reader.Close_Chunk();
    }
    return success;
}
void Restore_Loaded_Listeners(void* self){
    Restore_Deferred_Listeners(self,[](void* generator,std::int32_t signal,void* listener){
        (void)Get_Dispatcher();if(generator && listener)Attach_Registered_Listener(generator,signal,listener);
    });
}
}
