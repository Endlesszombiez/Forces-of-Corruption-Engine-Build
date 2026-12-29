#pragma once
#include <string>
namespace engine::unrest {
void Configure();
void Day(void* registry, void* const* planets, int count, unsigned cycle);
void Presence(void* planet);
void Ownership(void* planet);
void Destroyed(void* planet);
float Income(void* planet, float value);
bool Striking(void* planet);
struct Report {
    std::wstring Planet, Status, Detail, Forecast;
    int Level = 0;
    bool operator==(const Report&) const = default;
};
void Begin_Map();
void Map_Planet(void* planet, bool selected, float* color);
const Report* Selection();
}
