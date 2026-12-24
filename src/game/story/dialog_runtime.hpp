#pragma once
#include <cstdint>
#include "game/io/dynamic_vector.hpp"
#include "game/statics/msvc_stl.hpp"
namespace engine::story {
// Shared writable story-dialog records, originally 140a2a4d0..140a2a4df.
// The high capacity bit selects process-heap storage; a null pointer preserves
// the count/flags exactly until a caller explicitly changes them.
struct Dialog_Record {game_stl::String Text,Voice,Animation;void* Object;std::int32_t ID;std::uint8_t Flags[4];};
static_assert(sizeof(Dialog_Record)==0x70);
static_assert(offsetof(Dialog_Record,Voice)==0x20&&offsetof(Dialog_Record,Animation)==0x40);
static_assert(offsetof(Dialog_Record,Object)==0x60&&offsetof(Dialog_Record,ID)==0x68&&offsetof(Dialog_Record,Flags)==0x6c);
struct Dialog_Record_Storage {Dialog_Record* Data;std::int32_t Count;std::uint32_t Flags;};
static_assert(sizeof(Dialog_Record_Storage)==0x10);
static_assert(offsetof(Dialog_Record_Storage,Count)==8&&offsetof(Dialog_Record_Storage,Flags)==12);
// Dialog callbacks retain the full table, while the save code uses its payload.
struct Dialog_Record_Table {void* Reserved;Dialog_Record_Storage Records;};
static_assert(sizeof(Dialog_Record_Table)==0x18 && offsetof(Dialog_Record_Table,Records)==8);
inline Dialog_Record_Table& Dialog_Table() noexcept {static constinit Dialog_Record_Table value{};return value;}
inline Dialog_Record_Storage& Dialog_Records_State() noexcept {return Dialog_Table().Records;}
void Clear_Dialog_Records() noexcept;
void Allocate_Dialog_Records(std::int32_t count);
void Prepend_Dialog_Record(const char* name,std::int32_t chapter,const game_stl::String* text,
                           const game_stl::String* tag,void* value,std::uint8_t generated,std::uint8_t flag);
void Remove_Dialog_Record(std::int32_t index) noexcept;
// Frame of the latest story summary, originally 140b311f0 (zero-initialized).
inline std::uint32_t& Story_Summary_Frame() noexcept {static constinit std::uint32_t value{};return value;}
struct Dialog_Parameter {std::uint32_t Keyword,Type;void* Value;};
struct Dialog_Line {std::int32_t Number;std::uint32_t Padding;game_stl::Vector<Dialog_Parameter*> Parameters;};
struct Dialog_Script {game_stl::String Name;game_stl::Vector<Dialog_Line*> Lines;};
void Initialize_Dialog_Cache();
void Destroy_Dialog_Cache() noexcept;
void Clear_Dialog_Cache() noexcept;
void* Dialog_Cache();
template<class T>T* Dialog_Cache_As(){return static_cast<T*>(Dialog_Cache());}
void Erase_Dialog(const char*);
Dialog_Script* Find_Dialog(const char*);
bool Parse_Dialog(char*,void*);
std::uint32_t Load_Dialog(const char*,char*);
// Shared transmission/random-story owner, originally 140a2aba0..140a2ac87.
struct Random_Plot_Resource_Table {std::uint8_t Padding[0x10];std::int32_t Count;};
struct Random_Plot_State {
    std::uint32_t Sequence,Padding;
    void* SharedA;void* SharedB;void* FactionA;void* FactionB;
    Random_Plot_Resource_Table* FactionC;void* FactionD;
    DynamicVectorClass<void*> Owned,Enemies,OwnedPlanets,EnemyPlanets;
    void* Buffer;game_stl::String Script;
    const char* Format;const char* Portrait;const char* Text;const char* Intro;const char* Outro;
};
static_assert(sizeof(Random_Plot_State)==0xe8 && offsetof(Random_Plot_State,SharedA)==8);
static_assert(offsetof(Random_Plot_State,FactionC)==0x28 && offsetof(Random_Plot_State,Owned)==0x38);
static_assert(offsetof(Random_Plot_State,Enemies)==0x50 && offsetof(Random_Plot_State,OwnedPlanets)==0x68);
static_assert(offsetof(Random_Plot_State,EnemyPlanets)==0x80 && offsetof(Random_Plot_State,Buffer)==0x98);
static_assert(offsetof(Random_Plot_State,Script)==0xa0 && offsetof(Random_Plot_State,Format)==0xc0);
static_assert(offsetof(Random_Plot_State,Outro)==0xe0 && offsetof(Random_Plot_Resource_Table,Count)==0x10);
void* Construct_Random_Plot_State(void*);
// Original static teardown: script then four pointer vectors; preserves Buffer.
void Destroy_Random_Plot_State(void*) noexcept;
Random_Plot_State& Random_Plot_Generator();
std::int32_t Accept_Random_Plot(void*);
std::int32_t Cancel_Random_Plot(void*);
}
