#pragma once
namespace engine::modes {
void* Land_Pathfinder();
void* Land_Region_Pathfinder();
void* Dynamic_Land_Pathfinder();
void Install_Dynamic_Land_Pathfinder_Table(void*);
void Restore_Dynamic_Land_Holder();
void* Land_Position_Finder();
void Restore_Land_Position_Holder();
void Install_Land_Pathfinder_Table(void*);
void* Restore_Land_Pathfinder_Holder();
}
