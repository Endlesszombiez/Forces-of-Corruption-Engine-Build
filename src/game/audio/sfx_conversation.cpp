#include "sfx_conversation.hpp"
namespace audio {
namespace {
struct Owner {SFX_Conversation State;std::int32_t Phase=-1;~Owner(){State={};Phase=-1;}};
Owner& Conversation(){static Owner value;return value;}
}
SFX_Conversation& SFX_Conversation_State()noexcept{return Conversation().State;}
std::int32_t& SFX_Conversation_Phase()noexcept{return Conversation().Phase;}
}
