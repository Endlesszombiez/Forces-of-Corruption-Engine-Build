#pragma once
#include <cstdint>
namespace engine::steam {
struct Callback_Api {
    void(*Run)();
    void(*Register)(void*,std::int32_t);
    void(*Unregister)(void*);
    // Recovered PS callers forward raw RAX from this semantically void SDK API.
    std::uintptr_t(*Register_Result)(void*,std::uint64_t);
    void(*Unregister_Result)(void*,std::uint64_t);
};
class Callback_Service {
public:
    explicit Callback_Service(Callback_Api);
    void Run();
    void Register(void*,std::int32_t);
    void Unregister(void*);
    std::uintptr_t Register_Result(void*,std::uint64_t);
    void Unregister_Result(void*,std::uint64_t);
private:
    Callback_Api Api_;
};
Callback_Service& Callbacks();
}
