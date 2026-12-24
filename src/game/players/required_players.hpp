#pragma once
namespace players {
// Borrowed selected list; mode/lobby owners retain all list and record ownership.
void*& Required_Players() noexcept;
class Required_Players_Override {
 void* saved_;
public:
 explicit Required_Players_Override(void* replacement) noexcept;
 ~Required_Players_Override() noexcept;
 Required_Players_Override(const Required_Players_Override&)=delete;
 Required_Players_Override& operator=(const Required_Players_Override&)=delete;
};
}
