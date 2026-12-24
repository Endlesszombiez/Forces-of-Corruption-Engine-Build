#pragma once

namespace leaf {
// Original2a8730: notify each borrowed list element, evict resources, then reposition.
// Reuses the private AR owner; does not release list nodes or extend callback lifetime.
void Release_Object_List_Elements_AR(void* self);
}
