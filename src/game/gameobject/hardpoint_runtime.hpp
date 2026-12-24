#pragma once
namespace gameobject {
// HardPointClass native three-slot signal-listener dispatch. Storage/lifetime
// remains with its recovered constructor and deleting method.
void Install_Hardpoint_Table(void* hardpoint) noexcept;
}
