#pragma once
#include "game/events/event.hpp"

// Galactic special abilities. The scheduled queue and factory both own this type.
class SpecialAbilityEventClass final : public ScheduledEventClass {
public:
    static constexpr std::int32_t kEventType=13;
    SpecialAbilityEventClass();
    ~SpecialAbilityEventClass() override;
    SpecialAbilityEventClass(const SpecialAbilityEventClass&)=delete;
    SpecialAbilityEventClass& operator=(const SpecialAbilityEventClass&)=delete;

    void Execute() override;
    bool Pack(BitStreamClass*) override;
    bool Unpack(BitStreamClass*) override;

    alignas(8) std::byte Slice[0x20]{};
    alignas(8) std::byte Neutralize[0x68]{};
    alignas(8) std::byte Corruption[0x68]{};
    std::uint32_t Kind=0, Target=0x3fffff, Actor=0x3fffff;
    std::byte Extra[0x14]{};
};
static_assert(sizeof(SpecialAbilityEventClass)==0x158);
static_assert(offsetof(SpecialAbilityEventClass,Slice)==0x48);
static_assert(offsetof(SpecialAbilityEventClass,Neutralize)==0x68);
static_assert(offsetof(SpecialAbilityEventClass,Corruption)==0xd0);
static_assert(offsetof(SpecialAbilityEventClass,Kind)==0x138);
static_assert(offsetof(SpecialAbilityEventClass,Target)==0x13c);
static_assert(offsetof(SpecialAbilityEventClass,Actor)==0x140);
