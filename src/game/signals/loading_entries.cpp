#include "loading.hpp"
#include "attachment.hpp"
#include "game/chunk/chunk_reader.hpp"
#include "game/leaf/leaf_tu/leaf_api_tu.hpp"
#include "game/leaf/leaf_tl/leaf_api_tl.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include "game/leaf/leaf_tn/leaf_api_tn.hpp"
#include "game/leaf/leaf_sw/leaf_api_sw.hpp"
#include "game/leaf/leaf_or/leaf_api_or.hpp"
#include "core/hook.hpp"
namespace leaf {
std::uint32_t Load_Listener_Maps_TU(void* self,void* stream){return engine::signals::Load_Dispatcher(*static_cast<ChunkReaderClass*>(stream),*static_cast<engine::signals::Dispatcher_Layout*>(self));}
REIMPL_REPLACE(0x140221130,Load_Listener_Maps_TU);
std::uint32_t Load_Integer_Reference_Map_TL(void* input,void* map){return engine::signals::Load_Deferred_Map(*static_cast<ChunkReaderClass*>(input),*static_cast<engine::signals::Deferred_Map*>(map));}
REIMPL_REPLACE(0x140240d40,Load_Integer_Reference_Map_TL);
void Restore_Signal_Listeners_TS(void* self){Restore_Signal_Listeners_TN(self);}
REIMPL_REPLACE(0x140221810,Restore_Signal_Listeners_TS);
void Restore_Signal_Listeners_TN(void* self){engine::signals::Restore_Loaded_Listeners(self);}
REIMPL_REPLACE(0x1402215b0,Restore_Signal_Listeners_TN);
void Grow_Zero_Qwords_SW(void* self,std::uint64_t count){engine::signals::Grow_Zero_Pointers(self,count);}
REIMPL_REPLACE(0x1402219e0,Grow_Zero_Qwords_SW);
bool SignalGenerator_Attach_OR(void* object,std::int32_t key,void* listener){return engine::signals::Attach_Registered_Listener(object,key,listener);}
REIMPL_REPLACE(0x1402406c0,SignalGenerator_Attach_OR);
}
