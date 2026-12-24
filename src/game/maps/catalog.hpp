#pragma once
#include "game/statics/msvc_stl.hpp"
#include "game/io/dynamic_vector.hpp"
namespace engine::maps {
struct Point { std::uint32_t X,Y; };
struct Record {
    game_stl::String Filename;
    game_stl::WString Name,DisplayName,Description,UpperName;
    std::uint32_t Type,Flags,PlayerMask,Players,Version;
    std::uint8_t HasData,Early,PadB6[2];
    std::uint32_t CachedCRC;
    float ValueBC,ValueC0;
    std::uint8_t PadC4[4];
    DynamicVectorClass<Point> Points;
    void* Data;
    std::int32_t DataSize;
};
static_assert(sizeof(Record)==0xf0);
static_assert(offsetof(Record,CachedCRC)==0xb8);
static_assert(offsetof(Record,Points)==0xc8);
static_assert(offsetof(Record,Data)==0xe0);
struct Catalog { Record* Records; std::int32_t Count; };
static_assert(sizeof(Catalog)==0x10);
Catalog* Get();
void Construct(Record&) noexcept;
void Destroy(Record&);
void* Delete(void*,std::uint32_t flags);
void Clear(Catalog&);
void Shutdown();
// Consumes filename on accepted calls, including open failure or exception.
// Reentry is rejected before touching either argument; open failure leaves output intact.
void Parse(game_stl::String& ownedFilename,Record&);
void Enumerate(Catalog&);
void Append_Files(const char*,DynamicVectorClass<std::string>&);
Record* Find(Catalog&,const game_stl::String&);
game_stl::String* Empty(std::uintptr_t originalSlot);
void Destroy_Empty(std::uintptr_t originalSlot);
std::uint32_t CRC(Record*);
class ScopedRecord {
public:
    Record Value;
    ScopedRecord() noexcept {Construct(Value);}
    ~ScopedRecord();
    ScopedRecord(const ScopedRecord&)=delete;
    ScopedRecord& operator=(const ScopedRecord&)=delete;
};
}
