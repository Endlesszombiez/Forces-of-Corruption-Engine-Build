#pragma once
#include <charconv>
#include <istream>
#include <string>
#include <string_view>

namespace engine::hyper_jump {
struct Odds {
    int Loss = 75;
    int Hero = 5;
    int Arrival() const { return 100 - Loss; }
};

// Arrival and loss are complementary. Accept either key on its own, or a
// consistent pair. A bad pair never changes an independently valid hero rate.
inline Odds Parse_Odds(std::istream& input) {
    constexpr int missing = -1, invalid = -2;
    int loss = missing, arrival = missing, hero = missing;
    auto trim = [](std::string_view s) {
        const auto begin = s.find_first_not_of(" \t\r");
        if (begin == s.npos) return std::string_view{};
        return s.substr(begin, s.find_last_not_of(" \t\r") - begin + 1);
    };
    std::string line;
    while (std::getline(input, line)) {
        auto text = std::string_view(line).substr(0, line.find_first_of(";#"));
        if (text.starts_with("\xef\xbb\xbf")) text.remove_prefix(3);
        const auto split = text.find('=');
        if (split == text.npos) continue;
        const auto key = trim(text.substr(0, split));
        auto* field = key == "LossPercent" ? &loss : key == "ArrivalPercent" ? &arrival :
                      key == "HeroReturnPercent" ? &hero : nullptr;
        if (!field) continue;
        auto value = trim(text.substr(split + 1));
        if (value.empty() || *field != missing) { *field = invalid; continue; }
        int percent = 0;
        const auto end = value.data() + value.size();
        auto parsed = std::from_chars(value.data(), end, percent);
        *field = parsed.ec == std::errc{} && parsed.ptr == end && percent >= 0 && percent <= 100
            ? percent : invalid;
    }
    if (input.bad()) return {};
    Odds result;
    if (loss >= 0 && (arrival == missing || loss + arrival == 100)) result.Loss = loss;
    if (arrival >= 0 && loss == missing) result.Loss = 100 - arrival;
    if (hero >= 0) result.Hero = hero;
    return result;
}
Odds Read_Odds();
}
