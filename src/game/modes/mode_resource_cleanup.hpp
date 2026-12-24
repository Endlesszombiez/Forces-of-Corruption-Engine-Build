#pragma once
namespace engine::modes {
// Recovered record and FOW storage lifetimes; neither function deletes its owner.
void Reset_Buffered_Record(void* self) noexcept;
void Release_Fow_Grid_Resources(void* self);
}
