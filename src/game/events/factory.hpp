#pragma once
#include <cstddef>
#include <cstdlib>
#include <cstdint>

namespace events {
// Recovered factory ABI: two slots, Create then Type; no virtual destructor.
struct Factory_Table {
    void* (*Create)(void*);
    std::int32_t (*Type)(void*);
};
struct Factory { const Factory_Table* Table; };
static_assert(sizeof(Factory)==8 && sizeof(Factory_Table)==16);
using Exit_Registrar = int (*)(void (*)());

// Serialized startup/dispatch/shutdown, as with the recovered event queues.
// Registry owns its pointer array, never the factory instances or created events.
void* Register_Factory(Factory* factory);
bool Unregister_Factory(Factory* factory) noexcept;
void* Create_Event(std::int32_t type);
void* Construct_Base_Factory(void* self);
bool Destroy_Base_Factory(void* self) noexcept;
const Factory_Table* Base_Factory_Table() noexcept;
std::size_t Factory_Count() noexcept;
void Register_Factory_Shutdown(Exit_Registrar registrar=std::atexit);
inline void Register_Factory_Shutdown_Entry() { Register_Factory_Shutdown(); }
void Shutdown_Factories() noexcept;

// Exit registration failure removes the newly appended membership, preserving
// earlier duplicate registrations and the instance's previous table.
void Initialize_Factory(Factory& factory, const Factory_Table& table,
                        void (*cleanup)(), Exit_Registrar registrar);
}
