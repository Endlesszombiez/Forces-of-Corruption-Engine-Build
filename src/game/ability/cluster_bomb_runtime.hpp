#pragma once
namespace engine::abilities {
void Install_Cluster_Bomb_Table(void*) noexcept;
void* New_Cluster_Bomb();
void* Delete_Cluster_Bomb(void*,unsigned);
void* Delete_Cluster_Bomb_Adjusted(void*,unsigned);
const char* Cluster_Bomb_Name(void*);
bool Cluster_Bomb_Property(void*,void*,void*,void*);
}
