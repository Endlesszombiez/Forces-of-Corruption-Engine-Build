#pragma once
namespace engine::ai {
// Install only the vptr: count, chain, padding and member writes belong to the
// recovered constructor/destructor and retain their original order.
void Install_Goal_Reference_Base(void*) noexcept;
void Install_Goal_Listener_Base(void*) noexcept;
void Install_Instantiated_Goal_Tables(void*) noexcept;
void* Delete_Instantiated_Goal_Listener(void*, unsigned);
void* Delete_Instantiated_Goal_Diagnostics(void*, unsigned);
void* New_Instantiated_Goal_Diagnostic(void* diagnostics);
}
