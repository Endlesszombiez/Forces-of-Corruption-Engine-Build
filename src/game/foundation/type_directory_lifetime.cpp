#include "game/foundation/type_directory_lifetime.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/leaf/leaf_oy/leaf_api_oy.hpp"
#include "game/foundation/string_container_cleanup.hpp"
#include "core/hook.hpp"
namespace foundation {
namespace {
using Delete=void*(*)(void*,std::uint32_t);
void* Delete_Pointers(void* vector,std::uint32_t flags) {
    Destroy_Type_Pointer_Vector(vector);
    if(flags&1)Deallocate_Sized(vector,0x18);
    return vector;
}
void* Delete_Timestamps(void* vector,std::uint32_t flags) {
    Destroy_Type_Timestamp_Vector(vector);
    if(flags&1)Deallocate_Sized(vector,0x18);
    return vector;
}
void* Delete_References(void* vector,std::uint32_t flags) {
    Destroy_Type_Reference_Vector(vector);
    if(flags&1)Deallocate_Sized(vector,0x18);
    return vector;
}
Delete Pointer_Table[]={Delete_Pointers};
Delete Timestamp_Table[]={Delete_Timestamps};
Delete Reference_Table[]={Delete_References};
}
void Install_Type_Pointer_Vector_Table(void* vector) noexcept {static_cast<Type_Directory_Vector*>(vector)->Table=Pointer_Table;}
void Destroy_Type_Pointer_Vector(void* vector) {
    Install_Type_Pointer_Vector_Table(vector);
    free_dynamic_vector_storage(vector);
}
REIMPL_REPLACE(0x1403699b0,foundation::Destroy_Type_Pointer_Vector);
REIMPL_REPLACE(0x1400cca70,foundation::Destroy_Type_Pointer_Vector);
REIMPL_REPLACE(0x1400cced0,Delete_Pointers);
REIMPL_REPLACE(0x140370130,Delete_Pointers);
void Destroy_Type_Timestamp_Vector(void* vector) {
    static_cast<Type_Directory_Vector*>(vector)->Table=Timestamp_Table;
    free_dynamic_vector_storage(vector);
}
REIMPL_REPLACE(0x140407570,foundation::Destroy_Type_Timestamp_Vector);
REIMPL_REPLACE(0x140407730,Delete_Timestamps);
void Destroy_Type_Reference_Vector(void* vector) {
    static_cast<Type_Directory_Vector*>(vector)->Table=Reference_Table;
    leaf::DynamicVectorRefClass_Clear_OY(vector);
    Destroy_Type_Pointer_Vector(vector);
}
REIMPL_REPLACE(0x140407770,Delete_References);
void Initialize_Type_Directory_Storage(Type_Directory_Storage* directory) {
    InitializeCriticalSectionAndSpinCount(&directory->Lock,4000);
    directory->Types.CapacityFlags=0x80000000u;directory->Types.Data=nullptr;directory->Types.Count=0;
    directory->Types.Table=Reference_Table;
    directory->ByKey={nullptr,0};
    auto* tree=static_cast<Type_Directory_Node*>(Allocate(0x30));
    tree->Left=tree;tree->Parent=tree;tree->Right=tree;tree->Color=1;tree->Nil=1;
    directory->ByKey.Head=tree;directory->Filenames={nullptr,0};
    auto* list=static_cast<game_stl::ListNode*>(Allocate(0x30));
    list->Next=list;list->Prev=list;directory->Filenames.Head=list;
    directory->Timestamps.Table=Timestamp_Table;
    directory->ExtraTypes.Table=Pointer_Table;
    directory->Timestamps.Data=nullptr;directory->Timestamps.Count=0;directory->Timestamps.CapacityFlags=0;
    directory->Scripts={nullptr,nullptr,nullptr};directory->Indices=nullptr;directory->IndexCount=0;
    directory->ExtraTypes.Data=nullptr;directory->ExtraTypes.Count=0;directory->ExtraTypes.CapacityFlags=0x80000000u;
}
void Destroy_Type_Directory_Tree(Type_Directory_Tree* tree) {
    Erase_Trivial_Tree_Storage(tree->Head->Parent,0x30);
    Deallocate_Sized(tree->Head,0x30);
}
void Destroy_Type_Directory_Storage(Type_Directory_Storage* directory) {
    if(directory->Indices) {
        Deallocate_Sized(directory->Indices,4);directory->Indices=nullptr;directory->IndexCount=0;
    }
    Destroy_Type_Pointer_Vector(&directory->ExtraTypes);
    Destroy_Type_Directory_Records(&directory->Scripts);
    Destroy_Type_Timestamp_Vector(&directory->Timestamps);
    Destroy_Type_Directory_Filenames(&directory->Filenames);
    Destroy_Type_Directory_Tree(&directory->ByKey);
    Destroy_Type_Reference_Vector(&directory->Types);
    DeleteCriticalSection(&directory->Lock);
}
}
