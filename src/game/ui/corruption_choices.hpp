#pragma once
#include "game/io/dynamic_vector.hpp"
#include "game/leaf/leaf_py/leaf_api_py.hpp"
#include "game/leaf/leaf_ts/leaf_api_ts.hpp"
#include "game/statics/msvc_stl.hpp"
#include "game/ui/command_bar_runtime.hpp"

namespace engine::ui {
// CorruptionChoiceProperties populated by Populate_Slot_State_TJ.
struct Corruption_Choice {
    std::int32_t Kind;
    float Cost;
    DynamicVectorClass<void*> Units;
    std::int32_t RequiredUnits, Mission, RequiredMissions;
    DynamicVectorClass<void*> Planets;
    game_stl::String Text;
};
static_assert(offsetof(Corruption_Choice, Kind) == 0);
static_assert(offsetof(Corruption_Choice, Cost) == 4);
static_assert(offsetof(Corruption_Choice, Units) == 8);
static_assert(offsetof(Corruption_Choice, RequiredUnits) == 0x20);
static_assert(offsetof(Corruption_Choice, Mission) == 0x24);
static_assert(offsetof(Corruption_Choice, RequiredMissions) == 0x28);
static_assert(offsetof(Corruption_Choice, Planets) == 0x30);
static_assert(offsetof(Corruption_Choice, Text) == 0x48);
static_assert(sizeof(Corruption_Choice) == 0x68);

// The dialog copies these records. Hover must never borrow or modify its live vector.
struct Planet_Corruption_Choices : DynamicVectorClass<Corruption_Choice> {
    Planet_Corruption_Choices() : DynamicVectorClass{} {
        Install_Command_Vector(this, CommandVector::Corruption);
    }
    explicit Planet_Corruption_Choices(void* planet) : Planet_Corruption_Choices() {
        leaf::Append_Type_Selections_TS(this, 0, planet);
    }
    ~Planet_Corruption_Choices() { leaf::Clear_Type_Selection_Vector_PY(this); }
    Planet_Corruption_Choices(const Planet_Corruption_Choices&) = delete;
    Planet_Corruption_Choices& operator=(const Planet_Corruption_Choices&) = delete;
};
static_assert(sizeof(Planet_Corruption_Choices) == 0x18);
}
