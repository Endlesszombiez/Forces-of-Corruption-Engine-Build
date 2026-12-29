// cl /std:c++20 /EHsc /I src tools\test_hyper_jump.cpp
#include "game/profile/hyper_jump_odds.hpp"
#include "game/profile/enhancements.hpp"
#include "game/events/hyper_jump_returns.hpp"
#include <vector>
#include <sstream>
#include <stdexcept>
using namespace engine;

static void check(const char* text, int loss, int hero) {
    std::istringstream input(text);
    const auto odds = hyper_jump::Parse_Odds(input);
    if (odds.Loss != loss || odds.Arrival() != 100-loss || odds.Hero != hero)
        throw std::runtime_error(text);
}

static void check_returns() {
    story::Node head{}, first{}, second{}, unrelated{};
    story::Map flags{};
    flags.Head = &head;
    head.Next = &first;
    first.Next = &second;
    second.Next = &unrelated;
    unrelated.Next = &head;
    auto mark = [](story::Node& node, int owner, std::uint32_t type) {
        char name[32]{};
        hyper_jump::Hero_Flag(name,owner,type);
        std::memcpy(node.Value,name,32);
        node.Value[32] = 1;
    };
    mark(first,1,0xdeadbeef);
    mark(second,2,777);
    mark(unrelated,1,456);
    unrelated.Value[0] = 'X';
    std::vector<std::uint32_t> returned;
    auto accept = [&](std::uint32_t id) { returned.push_back(id); return true; };
    // An older save already passed the roll. A failed enqueue must be retried.
    auto no_roll = [](int) -> bool { throw std::runtime_error("Unexpected roll"); };
    hyper_jump::Release_Heroes(flags,3,no_roll,accept);
    hyper_jump::Release_Heroes(flags,1,no_roll,[](auto) { return false; });
    if (!returned.empty() || first.Value[32]!=1) throw std::runtime_error("Early hero return");
    hyper_jump::Release_Heroes(flags,1,no_roll,accept);
    hyper_jump::Release_Heroes(flags,1,no_roll,accept);
    hyper_jump::Release_Heroes(flags,2,no_roll,accept);
    if (returned != std::vector<std::uint32_t>{0xdeadbeef,777} || unrelated.Value[32]!=1)
        throw std::runtime_error("Wrong or repeated hero return");

    // Two heroes of one faction. The first misses twice and returns on the
    // third conquest. The second succeeds immediately and never rolls again.
    returned.clear();
    mark(first,1,123);
    mark(second,1,456);
    first.Value[32] = hyper_jump::Pending_Hero(5);
    second.Value[32] = hyper_jump::Pending_Hero(25);
    std::vector<int> draws{5,24,99,4};
    size_t index = 0;
    auto roll = [&](int chance) { return draws.at(index++) < chance; };
    hyper_jump::Release_Heroes(flags,2,no_roll,accept);
    hyper_jump::Release_Heroes(flags,1,roll,accept);
    if (returned != std::vector<std::uint32_t>{456} || index!=2)
        throw std::runtime_error("Missing independent hero rolls");
    hyper_jump::Release_Heroes(flags,1,roll,accept);
    if (returned.size()!=1 || index!=3) throw std::runtime_error("Missing retry");
    hyper_jump::Release_Heroes(flags,1,roll,accept);
    hyper_jump::Release_Heroes(flags,1,no_roll,accept);
    if (returned != std::vector<std::uint32_t>{456,123} || index!=4)
        throw std::runtime_error("Missing or duplicate return after retries");
}

int main() {
    check_returns();
    using namespace enhancements;
    Preferences options;
    constexpr auto jump = Feature::Hyper_Jumping;
    if (options.Enabled(jump)) return 1;
    options.Selected[static_cast<size_t>(jump)] = true;
    if (options.Enabled(jump)) return 2;
    options.Master = true;
    if (!options.Enabled(jump)) return 3;
    check("",75,5);
    check("LossPercent=0\nHeroReturnPercent=100",0,100);
    check("ArrivalPercent=0\nHeroReturnPercent=0",100,0);
    check("LossPercent=40\nArrivalPercent=60\nHeroReturnPercent=17",40,17);
    check("LossPercent=40\nArrivalPercent=65\nHeroReturnPercent=4",75,4);
    check("LossPercent=-1\nHeroReturnPercent=101",75,5);
    check("ArrivalPercent=101\nHeroReturnPercent=4.5",75,5);
    check("LossPercent=5junk\nHeroReturnPercent=9",75,9);
    check("LossPercent=20\nLossPercent=15\nHeroReturnPercent=",75,5);
    check("\xef\xbb\xbfLossPercent = 62 ; note\r\n HeroReturnPercent= 8 # note\r\n",62,8);
    check("LossPercent=2147483649\nHeroReturnPercent=-1",75,5);
}
