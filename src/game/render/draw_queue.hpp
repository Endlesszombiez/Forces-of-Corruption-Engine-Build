#pragma once
#include "draw_primitive.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
namespace engine::graphics {
// Borrowed, ordered pointers. Callers serialize mutations and resource lifetimes.
using Draw_Queue=foundation::OwnedTrivialVector<Draw_Primitive*>;
Draw_Queue& Queued_Draw_Primitives();
// Preflight ownership changes before releasing queued resources.
void Require_Draw_Queue_Mutation();
void* Queue_Draw_Primitive(void*);
// Reserves the entire group before publishing any borrowed aliases.
void Queue_Draw_Primitives(void* const*,unsigned);
void Queue_Draw_Primitive_Pair(void*,void*);
bool Remove_Queued_Draw_Primitive(void*);
void Finalize_Draw_Queue();
std::int32_t Count_Queued_Primitives(std::int32_t*,std::int32_t*);
std::int32_t Write_Queued_Primitive_Vertices(std::int32_t,std::int32_t*);
void Draw_Queued_Primitive_Batches(std::int32_t,std::uint32_t,int quality);
// Large queues split at16383 quads, the strict ring limit. Successfully drawn
// prefixes retire immediately; failure retains only work not yet submitted.
void Flush_Draw_Queue(int quality);
}
