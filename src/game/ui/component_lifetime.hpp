#pragma once
#include <cstddef>
namespace engine::ui {
// Resource slot zero precedes subtype destruction and exact-sized deallocation.
void Destroy_Component(void*,std::size_t allocation_size=0);
// Retire objective-panel clones while retaining their reusable pointer storage.
void Clear_Objective_Widgets(void*);
void Clear_Component_Payloads(void*);
}
