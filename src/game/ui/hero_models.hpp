#pragma once
#include <cstddef>
#include <cstdint>
namespace engine::ui {
// Genuine asset path/category counts, with one retryable transaction per owner.
void Initialize_Hero_Models(void*);
void Drain_Hero_Model_Pending(void*);
void Clear_Hero_Models(void*);
std::uintptr_t Initialize_Corruption_Model(void*);
// Resolve private rollback transactions before their borrowed scenes die.
void Drain_Command_Model_Pending(void*);
// Published model references also survive native scene-resource clearing.
void Clear_Command_Models(void*);
std::size_t Hero_Model_Pending_Owners() noexcept;
}
