#pragma once
#include <array>
#include <cstdint>
#include <string_view>
namespace gui {
// Native engine interface. This replaces the component enum converter at all
// source consumers; it is not the recovered executable's legacy hash-map ABI.
class ComponentRegistry {
public:
    static constexpr std::uint32_t Count=88;
    ComponentRegistry() noexcept;
    bool Find(std::string_view name,std::int32_t* id) const noexcept;
    std::string_view Name(std::uint32_t id) const noexcept;
private:
    std::array<std::string_view,Count> names_;
};
class GadgetRegistry {
public:
    static constexpr std::uint32_t Count=18,Named_Count=17;
    GadgetRegistry() noexcept;
    bool Find(std::string_view name,std::int32_t* id) const noexcept;
    std::string_view Name(std::uint32_t id) const noexcept;
private:
    // Slot 16 is deliberately unnamed in the recovered registration list.
    std::array<std::string_view,Count> names_;
};
GadgetRegistry* Create_Gadgets();
void Destroy_Gadgets(GadgetRegistry*) noexcept;
const GadgetRegistry* Gadgets() noexcept;
bool Find_Gadget(std::string_view name,std::int32_t* id) noexcept;
ComponentRegistry* Create_Components();
void Destroy_Components(ComponentRegistry*) noexcept;
// GUI startup/shutdown are serialized by the engine, as with the GUI owner.
// Reinitialization publishes only after construction succeeds.
void Initialize_Registries();
void Shutdown_Registries() noexcept;
const ComponentRegistry* Components() noexcept;
bool Find_Component(std::string_view name,std::int32_t* id) noexcept;
}
