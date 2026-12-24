#pragma once

namespace leaf {
// Borrowed 12-byte lookup; the private owner retains its conditional default-record guard.
void* Find_Entry12_For_Key(void* self, void* key);
}
