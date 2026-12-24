#include "game/production/construction_record.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
#include "game/modes/mode_vectors.hpp"
namespace engine::production {
namespace {
struct Type_Link {std::uintptr_t Reserved;const Type_Link* Parent;};
const Type_Link signal_type{0,nullptr};
const Type_Link ability_signal_type{0,&signal_type};
const Type_Link unloaded_type{0,&signal_type};
const Type_Link ownership_type{0,&signal_type};
const Type_Link object_owner_type{0,&signal_type};
const Type_Link unit_damaged_type{0,&signal_type};
const void* Unloaded_Descriptor(void*) noexcept {return Reinforcements_Unloaded_Type();}
const Type_Link construction_type{0,&signal_type};
const void* Descriptor(void*) noexcept {return Construction_Type();}
const void* Base_Descriptor(void*) noexcept {return Signal_Data_Type();}
struct Methods {const void*(*Descriptor)(void*);void*(*Delete)(void*,std::uint32_t);};
void* Delete_Base(void*,std::uint32_t) noexcept;
const Methods base_table{Base_Descriptor,Delete_Base};
const Methods ability_signal_table{Ability_Signal_Descriptor,Delete_Ability_Signal};
void* Delete_Base(void* object,std::uint32_t flags) noexcept {
 *static_cast<const Methods**>(object)=&base_table;
 if(flags&1)foundation::Deallocate_Sized(object,8);
 return object;
}
const Methods table{Descriptor,Delete_Construction_Record};
const Methods unloaded_table{Unloaded_Descriptor,Delete_Reinforcements_Unloaded};
const Methods ownership_table{Ownership_Change_Descriptor,Delete_Ownership_Change};
const Methods object_owner_table{Object_Owner_Change_Descriptor,Delete_Object_Owner_Change};
const Methods unit_damaged_table{Unit_Damaged_Descriptor,Delete_Object_Owner_Change};
}
const void* Unit_Damaged_Type() noexcept{return &unit_damaged_type;}
const void* Unit_Damaged_Descriptor(void*) noexcept{return Unit_Damaged_Type();}
const void* Unit_Damaged_Table() noexcept{return &unit_damaged_table;}
void Install_Unit_Damaged_Table(void* p) noexcept{*static_cast<const Methods**>(p)=&unit_damaged_table;}
const void* Object_Owner_Change_Type() noexcept {return &object_owner_type;}
const void* Object_Owner_Change_Descriptor(void*) noexcept {return Object_Owner_Change_Type();}
const void* Object_Owner_Change_Table() noexcept {return &object_owner_table;}
void Install_Object_Owner_Change_Table(void* p) noexcept {*static_cast<const Methods**>(p)=&object_owner_table;}
void* Delete_Object_Owner_Change(void* p,std::uint32_t flags) noexcept {
 Install_Signal_Data_Table(p);
 if(flags&1)foundation::Deallocate_Sized(p,0x18);
 return p;
}
const void* Ownership_Change_Type() noexcept {return &ownership_type;}
const void* Ownership_Change_Descriptor(void*) noexcept {return Ownership_Change_Type();}
const void* Ownership_Change_Table() noexcept {return &ownership_table;}
void Install_Ownership_Change_Table(void* p) noexcept {*static_cast<const Methods**>(p)=&ownership_table;}
void* Delete_Ownership_Change(void* p,std::uint32_t flags) noexcept {
 Install_Signal_Data_Table(p);
 if(flags&1)foundation::Deallocate_Sized(p,0x30);
 return p;
}
const void* Reinforcements_Unloaded_Type() noexcept {return &unloaded_type;}
void Install_Reinforcements_Unloaded_Table(void* p) noexcept {*static_cast<const Methods**>(p)=&unloaded_table;}
void* Delete_Reinforcements_Unloaded(void* p,std::uint32_t flags) noexcept {
 engine::modes::Delete_Object_Pointers(static_cast<unsigned char*>(p)+8,0);
 Install_Signal_Data_Table(p);
 if(flags&1)foundation::Deallocate_Sized(p,0x20);
 return p;
}
const void* Construction_Type() noexcept {return &construction_type;}
const void* Ability_Signal_Type() noexcept {return &ability_signal_type;}
const void* Ability_Signal_Descriptor(void*) noexcept {return Ability_Signal_Type();}
const void* Ability_Signal_Table() noexcept {return &ability_signal_table;}
void Install_Ability_Signal_Table(void* p) noexcept {*static_cast<const Methods**>(p)=&ability_signal_table;}
void* Delete_Ability_Signal(void* p,std::uint32_t flags) noexcept {
 Install_Signal_Data_Table(p);
 if(flags&1)foundation::Deallocate_Sized(p,0x10);
 return p;
}
const void* Signal_Data_Type() noexcept {return &signal_type;}
void Install_Signal_Data_Table(void* p) noexcept {*static_cast<const Methods**>(p)=&base_table;}
void Install_Construction_Table(void* object) noexcept {*static_cast<const Methods**>(object)=&table;}
void* Delete_Construction_Record(void* object,std::uint32_t flags) noexcept {
 *static_cast<const Methods**>(object)=&base_table;
 if(flags&1)foundation::Deallocate_Sized(object,0x38);
 return object;
}
REIMPL_REPLACE(0x1402acf90,Base_Descriptor);
REIMPL_REPLACE(0x14029ba20,Delete_Base);
REIMPL_REPLACE(0x140401c40,Descriptor);
REIMPL_REPLACE(0x1403ffee0,Delete_Construction_Record);
}
