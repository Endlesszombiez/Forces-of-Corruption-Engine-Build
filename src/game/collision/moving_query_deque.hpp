#pragma once

namespace collision {
// One process-wide scratch deque. Nodes and payloads remain borrowed.
// Query traversal, shutdown and recursive use require external serialization.
void* Moving_Query_Deque();
void* Peek_Moving_Query_Deque() noexcept;
void Shutdown_Moving_Query_Deque() noexcept;
}
