#include "reference_fixup_runtime.hpp"
#include "saved_pointer_diagnostics.hpp"
#include "game/core/debug.hpp"
namespace foundation {
void report_saved_pointer_linkage_miss(bool alternate,const Save_Pointer_Link& record){
    Debug_Printf(alternate?"%s(%d) : SaveLoadClass::Map_Test_Pointer_Linkage -- Object at 0x%8.8X was not saved!\n":"%s(%d) : SaveLoadClass::Test_Pointer_Linkage -- Object at 0x%8.8X was not saved!\n",record.File,record.Line,record.Object);
}
void report_reference_fixup_miss(std::uint64_t saved,std::uint64_t auxiliary,std::int32_t flags){
    Debug_Printf("%s(%d) : SaveLoadClass::Map_Pointer -- Request to fixup old pointer 0x%8.8X failed!\n",reinterpret_cast<const char*>(auxiliary),flags,static_cast<unsigned>(saved));
}
}
