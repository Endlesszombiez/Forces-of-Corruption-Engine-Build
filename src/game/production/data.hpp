#pragma once
#include <array>
#include "game/foundation/hash_map_layout.hpp"
#include "game/foundation/modifier_reduction.hpp"
#include "game/foundation/owned_trivial_vector.hpp"
#include "game/foundation/signal_listener.hpp"
#include "game/render/scene_object_lists.hpp"
#include "game/render/ref_count.hpp"
class ChunkWriterClass;
namespace engine::production {
class Planet_Build_Task final:public MultiLinkedListMember,public RefCountClass {
public:
 Planet_Build_Task() noexcept;
 ~Planet_Build_Task() override=default;
 static void* operator new(std::size_t size){return foundation::Allocate(size);}
 static void operator delete(void* p) noexcept{foundation::Deallocate(p);}
 void* Type=nullptr;void* Planet=nullptr;void* Argument=nullptr;void* Plan=nullptr;
 std::uint64_t Sentinel=0x5d5e0b6b;
 std::uint8_t Flag=1,Padding49[3];std::uint8_t State[8]{};std::int32_t Index=-1;
};
class Planet_Task_List final:public graphics::Generic_Object_List {
public:~Planet_Task_List() override;
};
class Planet_Build_Queue final:public SignalListenerClass {
public:
 explicit Planet_Build_Queue(std::int32_t category);
 ~Planet_Build_Queue() override;
 void Receive_Signal(void*,std::int32_t,void*) override;
 static void* operator new(std::size_t size){return foundation::Allocate(size);}
 static void operator delete(void* p) noexcept{foundation::Deallocate(p);}
 Planet_Task_List* Tasks=nullptr;void* Selected=nullptr;
 std::int32_t Index=-1;std::uint32_t Padding24;void* Field28=nullptr;
 std::int32_t RandomToken=0;std::uint32_t Padding34;
 game_stl::Vector<std::array<std::uint8_t,0x18>> Records{};
 std::int32_t Field50=0,Category;
};
class Modifier_Map final {
public:
 using Layout=foundation::HashMapLayout<std::uint64_t,modifiers::Reduction<float>>;
 Layout Value;
 Modifier_Map();~Modifier_Map();
 Modifier_Map(const Modifier_Map&)=delete;Modifier_Map& operator=(const Modifier_Map&)=delete;
};
class Production_Data final {
public:
 Production_Data();~Production_Data();
 virtual std::uint32_t Save(ChunkWriterClass* writer);
 virtual std::uint32_t Load(void* reader);
 static void* operator new(std::size_t size){return foundation::Allocate(size);}
 static void operator delete(void* p) noexcept{foundation::Deallocate(p);}
 foundation::OwnedTrivialVector<void*> Queues[2];
 Planet_Build_Queue* Tasks[2]{};
 Modifier_Map Maps[2];
};
void* Construct_Task_List(void*);
void* Delete_Task_List(void*,std::uint32_t);
void* Delete_Planet_Task(void*,std::uint32_t);
void* Delete_Planet_Task_Reference(void*,std::uint32_t);
}
