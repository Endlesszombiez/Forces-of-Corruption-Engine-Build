#pragma once
namespace engine::modifiers {
// Existing native one-slot functor tables. Legacy void-pointer callers only read
// these immutable tables; each keeps a separate local functor object (vptr).
void* Float_Plus_Table() noexcept;
void* Float_Greater_Table() noexcept;
void* Int_Plus_Table() noexcept;
void* Int_Greater_Table() noexcept;
}
