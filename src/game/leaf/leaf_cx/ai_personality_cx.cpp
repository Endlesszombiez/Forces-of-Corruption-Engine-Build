#include "game/foundation/property_registry.hpp"
#include "leaf_api_cx.hpp"
#include "core/hook.hpp"
#include "game/statics/static_templates.hpp"
#include <cstdint>
#include <string>
#include "game/leaf/leaf_api.hpp"
#include "game/leaf/leaf_rz/leaf_api_rz.hpp"
namespace leaf {
// Original type name AIPersonalityDataClass is preserved in the native error.
// Process every sibling even after an unrecognized key; validate the two
// probabilities only after all fields were recognized.
std::uint32_t Load_AI_Personality_Properties_CX(void* self,void* cursor) {
    bool recognized=true;std::uint32_t next;
    do {
        {
            std::string name,value;
            static_cast<std::uint32_t>(leaf::Xml_Cursor_Get_Name(cursor,&name));
            static_cast<std::uint32_t>(leaf::Xml_Cursor_Get_Text(cursor,&value));
            const auto result=statics::Script_Dispatch_Thunk<0x140a3f8f0,0x208,2>(static_cast<void*>(foundation::Property_Indexes()),reinterpret_cast<std::uint64_t>(&name),reinterpret_cast<std::uint64_t>(&value),reinterpret_cast<std::uint64_t>(self),reinterpret_cast<std::uint64_t>(cursor),false);
            if(!std::uint8_t(result)) {
                leaf::Debug_Printf_RZ("Key-Value pair (%s, %s) is not recognized by AIPersonalityDataClass!",name.c_str(),value.c_str());recognized=false;
            }
            next=static_cast<std::uint32_t>(leaf::Xml_Cursor_Next_Sibling(cursor));
        }
    }while(next==0);
    return recognized && Validate_Probability_Pair_CX(self)?1U:0U;
}
REIMPL_REPLACE(0x1406cc2e0,Load_AI_Personality_Properties_CX);
}
