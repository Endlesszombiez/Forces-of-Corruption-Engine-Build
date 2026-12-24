#include "leaf_api_cu.hpp"
#include "core/hook.hpp"
#include "game/text/text_record.hpp"
namespace leaf {
void* Copy_And_Register_Text_Record_CU(void* object,const void* input) {
    return engine::text::Copy_Text_Record(object,input);
}
REIMPL_REPLACE(0x14026ccb0,Copy_And_Register_Text_Record_CU);
}
