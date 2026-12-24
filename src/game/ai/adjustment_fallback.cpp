#include "adjustment_fallback.hpp"
#include "game/leaf/leaf_jp/leaf_api_jp.hpp"
#include <algorithm>
#include <atomic>
#include <cstring>
namespace engine::ai {
namespace {
template<bool Player>struct Holder;
template<bool Player>std::atomic<Holder<Player>*> live{nullptr};
struct Text {
 game_stl::String Value{};
 Text(){game_stl::Construct_Empty(&Value);}
 ~Text(){game_stl::Tidy(&Value);}
};
template<bool Player>struct Holder {
 Difficulty_Record Value{};
 Holder(){
  constexpr char playerName[]="Internal_Dummy_Adjustment";
  constexpr char personalityName[]="_Internal_Dummy_Adjustment";
  static_assert(sizeof(playerName)==26&&sizeof(personalityName)==27);
  constexpr unsigned length=Player?25:26;
  game_stl::Construct_Empty(&Value.Name);
  Text temporary;
  temporary.Value.Pointer=static_cast<char*>(game_stl::Game_New(0x20));
  temporary.Value.Size=length;temporary.Value.Capacity=0x1f;
  std::memcpy(temporary.Value.Pointer,Player?playerName:personalityName,length);
  temporary.Value.Pointer[length]=0;
  try{leaf::Copy_String_Construct(&Value.Name,&temporary.Value);std::fill_n(Value.Adjustments,14,1.0f);}
  catch(...){game_stl::Tidy(&Value.Name);throw;}
  live<Player>.store(this,std::memory_order_release);
 }
 ~Holder(){live<Player>.store(nullptr,std::memory_order_release);game_stl::Tidy(&Value.Name);}
};
template<bool Player>Difficulty_Record* Get(){static Holder<Player> owner;return &owner.Value;}
template<bool Player>void Cleanup() noexcept {
 // Shutdown aliases must never cause first access. Cleanup only the string;
 // the original guards leave record identity and writable factors intact.
 if(auto* owner=live<Player>.load(std::memory_order_acquire))game_stl::Tidy(&owner->Value.Name);
}
}
Difficulty_Record* Player_Adjustment_Dummy(){return Get<true>();}
Difficulty_Record* Personality_Adjustment_Dummy(){return Get<false>();}
void Shutdown_Player_Adjustment_Dummy() noexcept{Cleanup<true>();}
void Shutdown_Personality_Adjustment_Dummy() noexcept{Cleanup<false>();}
}
