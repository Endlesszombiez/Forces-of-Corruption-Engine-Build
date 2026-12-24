#include "registry.hpp"
#include "game/statics/static_templates.hpp"
#include "game/leaf/leaf_ada/leaf_api_ada.hpp"
#include <cstdlib>
#include <cstring>
namespace engine::ability {
namespace {
void Defaults(Record& record) noexcept {
    std::memset(record.Icon.Buffer,0,8);record.Icon.Size=0;record.Icon.Capacity=15;
    record.Active=1;record.Command=-1;record.Flags.All=0x01000101;record.Alternate=0;
}
struct Table {
    Record Values[Record_Count]{};
    Table(){for(auto& record:Values)Defaults(record);}
    ~Table(){for(std::size_t i=Record_Count;i;--i)game_stl::Tidy(&Values[i-1].Icon);}
};
Table& Owned(){static Table table;return table;}
}
Record* Records(){return Owned().Values;}
void Destroy_Records() noexcept {auto* records=Records();for(std::size_t i=Record_Count;i;--i)game_stl::Tidy(&records[i-1].Icon);}
void Reset_Records(){
    // Repeated native initialization releases owned strings before replacing their
    // headers; original IR assumed first use and leaked a repeated populated table.
    Destroy_Records();for(auto& record:Owned().Values)Defaults(record);
}
std::int32_t Initialize_Records_At_Exit(){Reset_Records();return std::atexit(leaf::Destroy_String_Record_Array_ADA);}
std::int32_t Command(const void* table,std::uint32_t index){
    if(index>=Record_Count)return -1;
    std::int32_t value;std::memcpy(&value,static_cast<const unsigned char*>(table)+index*sizeof(Record)+0x24,4);return value;
}
std::uint8_t Flag20(const void* table,std::uint32_t index){return statics::Record_Flag_Or_Zero<0x20>(static_cast<const std::uint8_t*>(table),index);}
std::uint8_t Flag28(const void* table,std::uint32_t index){return statics::Record_Flag_Or_Zero<0x28>(static_cast<const std::uint8_t*>(table),index);}
std::uint8_t Flag29(const void* table,std::uint32_t index){return statics::Record_Flag_Or_Zero<0x29>(static_cast<const std::uint8_t*>(table),index);}
std::uint8_t Flag2a(const void* table,std::uint32_t index){return statics::Record_Flag_Or_Zero<0x2a>(static_cast<const std::uint8_t*>(table),index);}
std::uint8_t Flag2b(const void* table,std::uint32_t index){return statics::Record_Flag_Or_Zero<0x2b>(static_cast<const std::uint8_t*>(table),index);}
std::uint8_t Flag2c(const void* table,std::uint32_t index){return statics::Record_Flag_Or_Zero<0x2c>(static_cast<const std::uint8_t*>(table),index);}
REIMPL_REPLACE(0x140018750,Initialize_Records_At_Exit);
REIMPL_REPLACE(0x14043ead0,Command);
}
namespace leaf {
void Destroy_String_Record_Array_ADA(){engine::ability::Destroy_Records();}
REIMPL_REPLACE(0x1407f1410,Destroy_String_Record_Array_ADA);
}
