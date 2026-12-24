#pragma once
#include <cstddef>
#include <cstdint>
namespace engine::modes::fog {
// Nonpolymorphic recovered owner; scene/mode and entry type are borrowed.
struct Entry {void* Model;void* VectorTable;float (*Points)[3];std::int32_t PointCount;std::uint32_t CapacityFlags;std::int32_t ObjectId;std::uint8_t Padding24[4];void* Type;std::int32_t Player;std::uint8_t Dirty,Padding35[3];};
struct Node {Node *Left,*Parent,*Right;std::uint8_t Color,Nil,Padding1a[6];std::int32_t Key;std::uint8_t Padding24[4];Entry* Value;};
struct Tree {Node* Head;std::uint64_t Size;void* Scene;void* Mode;};
static_assert(sizeof(Entry)==0x38&&offsetof(Entry,Points)==0x10&&offsetof(Entry,CapacityFlags)==0x1c&&offsetof(Entry,ObjectId)==0x20&&offsetof(Entry,Type)==0x28&&offsetof(Entry,Dirty)==0x34);
static_assert(sizeof(Node)==0x30&&offsetof(Node,Color)==0x18&&offsetof(Node,Key)==0x20&&offsetof(Node,Value)==0x28);
static_assert(sizeof(Tree)==0x20&&offsetof(Tree,Scene)==0x10&&offsetof(Tree,Mode)==0x18);
class Operation {public:explicit Operation(void*);~Operation();static void Check(void*);Operation(const Operation&)=delete;Operation& operator=(const Operation&)=delete;private:void* Object;Operation* Previous;static thread_local Operation* Active;};
void* Construct(void*);
bool Capture(void*);
using Capture_Function=bool(*)(void*);
void* Create(Capture_Function=Capture);
void* Replace(void*,Capture_Function=Capture);
void Clear(void*);
void Release(void*);
void* Delete(void*,std::uint32_t);
void* Delete_Entry(void*,std::uint32_t);
void* Cache(void*,void* object);
void* Remove(void*,void* object);
struct Update_Callbacks {void* Context;void(*Animate)(void*,void*);bool(*Exists)(void*,std::int32_t);bool(*Visible)(void*,const float*);};
void Update(void*,const Update_Callbacks&);
}
