#pragma once
namespace engine::signals {
// Native singleton provider;shared registry and traced destruction adapters retain
// their explicitly separated production context boundaries.
// Peek does not allocate;Get constructs/registers transactionally before publication.
void* Peek_Dispatcher() noexcept;
void* Get_Dispatcher();
// Production uses the traced TO adapter;both paths execute native delivery.
void Dispatch_Destruction_Signal(void* generator);
}
