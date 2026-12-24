#include "game/render/renderable.hpp"
#include "game/render/model_access.hpp"
namespace engine::graphics {
namespace {constexpr Renderable_Type root{0,nullptr};constexpr Renderable_Type particle{0,&root};}
const Renderable_Type* Base_Renderable_Type() noexcept{return &root;}
const Renderable_Type* Scene_Renderable_Type() noexcept{static const Renderable_Type type{0,Base_Renderable_Type()};return &type;}
const Renderable_Type* Particle_Runtime_Type() noexcept{return &particle;}
void* Emitter_Type_Identity() noexcept {static Renderable_Type type{0,Base_Renderable_Type()};return &type;}
void* Particle_Group_Type_Identity() noexcept {static Renderable_Type type{0,Base_Renderable_Type()};return &type;}
void* Hierarchy_Type_Identity() noexcept {static Renderable_Type type{0,Base_Renderable_Type()};return &type;}
void* Model_Gate_Type_Identity() noexcept {static Renderable_Type type{0,Base_Renderable_Type()};return &type;}
}

REIMPL_REPLACE(0x14013cac0,engine::graphics::Emitter_Type_Identity);
REIMPL_REPLACE(0x140175f40,engine::graphics::Particle_Group_Type_Identity);
