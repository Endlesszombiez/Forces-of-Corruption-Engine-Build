#include "game/io/random_history.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/leaf/leaf_ta/leaf_api_ta.hpp"
#include "game/leaf/leaf_ub/leaf_api_ub.hpp"
#include "core/hook.hpp"
#include <cstring>
namespace engine::logging {
namespace {
struct Name {
    game_stl::String Storage,Message,Stack;
    const char* Path="_RandomHistory.txt";
    Name(){game_stl::Construct_Empty(&Storage);game_stl::Construct_Empty(&Message);game_stl::Construct_Empty(&Stack);}
    ~Name(){game_stl::Tidy(&Stack);game_stl::Tidy(&Message);game_stl::Tidy(&Storage);}
};
Name& Get(){static Name value;return value;}
}
game_stl::String* Stack_Log_Message(){return &Get().Message;}
game_stl::String* Stack_Log_Stack(){return &Get().Stack;}
void Clear_Stack_Log_Message() noexcept{game_stl::Tidy(&Get().Message);}
void Clear_Stack_Log_Stack() noexcept{game_stl::Tidy(&Get().Stack);}
void Set_Random_History_Name(const char* text){auto& value=Get();leaf::Assign_String_TA(&value.Storage,text,std::strlen(text));value.Path=value.Storage.c_str();}
const char* Random_History_Name(){return Get().Path;}
}
namespace leaf {void Set_Random_History_Name_UB(const char* text){engine::logging::Set_Random_History_Name(text);}}
REIMPL_REPLACE(0x1401fffd0,leaf::Set_Random_History_Name_UB);
REIMPL_REPLACE(0x140200080,engine::logging::Random_History_Name);
