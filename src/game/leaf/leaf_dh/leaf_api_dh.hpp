#pragma once
#include <cstdint>
// Leaf routines in group leaf_dh that other recovered code calls directly.
// Object parameters are untyped; the definitions cast them to their own partial
// layouts. Original names are unknown; the names describe what each routine does.

namespace leaf {

// 0x140557c20: applies the pending command (id at +0x24c, not -1) to target
// through 0x1403a92f0, then resets the id to -1. Null target is a no-op.
void Flush_Pending_Command_To_Target(void* self, void* target);

// 0x1405591b0: loads the pending command from source (through 0x140395590).
// Null source is a no-op.
void Load_Pending_From_Source(void* self, void* source);

}  // namespace leaf

namespace leaf_dh { bool Claim_Index_From_Manager(void*); } // 0x140557ba0

namespace leaf {
// Existing native56c230: source gates,all-or-nothing energy clamp,consumed amount.
float Absorb_Projectile_Energy_DH(void* behavior,void* object,std::uint32_t cause,float amount,const void* source);
}

namespace leaf_dh { std::uint32_t Update_Name_Checksum(void*); }
