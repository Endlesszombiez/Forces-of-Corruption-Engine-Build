#pragma once
#include <cstdint>
namespace events {
// The retained body reads this slot; restore its prior value on every exit.
class Replay_Flag_Borrow {
public:
 Replay_Flag_Borrow(std::uint8_t& slot,std::uint8_t current) noexcept:Slot(slot),Previous(slot){Slot=current;}
 ~Replay_Flag_Borrow(){Slot=Previous;}
 Replay_Flag_Borrow(const Replay_Flag_Borrow&)=delete;
private:std::uint8_t& Slot;std::uint8_t Previous;
};
}
