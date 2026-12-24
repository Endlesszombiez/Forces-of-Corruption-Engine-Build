#include "render_pointer_vectors.hpp"
#include "game/foundation/dynamic_vector_storage.hpp"
#include "game/foundation/memory.hpp"
#include "core/hook.hpp"
namespace engine::ui {
namespace {using Delete=void*(*)(void*,std::uint32_t);const Delete table[]={Delete_Render_Pointer_Vector};
DynamicVectorClass<void*> Make(){DynamicVectorClass<void*> v{};Install_Render_Pointer_Vector(&v);return v;}}
void Install_Render_Pointer_Vector(void* p) noexcept{*static_cast<const Delete**>(p)=table;}
void Destroy_Render_Pointer_Vector(void* p){Install_Render_Pointer_Vector(p);foundation::free_dynamic_vector_storage(p);}
void* Delete_Render_Pointer_Vector(void* p,std::uint32_t flags){Destroy_Render_Pointer_Vector(p);if(flags&1)foundation::Deallocate_Sized(p,0x18);return p;}
DynamicVectorClass<void*>& Point_Label_Vector(){static auto v=Make();return v;}
DynamicVectorClass<void*>& Timed_Text_Vector(){static auto v=Make();return v;}
void Destroy_Point_Label_Storage(){Destroy_Render_Pointer_Vector(&Point_Label_Vector());}
void Destroy_Timed_Text_Storage(){Destroy_Render_Pointer_Vector(&Timed_Text_Vector());}
REIMPL_REPLACE(0x140046420,Destroy_Render_Pointer_Vector);
REIMPL_REPLACE(0x140046dd0,Delete_Render_Pointer_Vector);
REIMPL_REPLACE(0x1401f3210,Destroy_Render_Pointer_Vector);
REIMPL_REPLACE(0x1401f3490,Delete_Render_Pointer_Vector);
REIMPL_REPLACE(0x1407ea670,Destroy_Point_Label_Storage);
REIMPL_REPLACE(0x1407f1710,Destroy_Timed_Text_Storage);
}

namespace engine::ui {
DynamicVectorClass<void*>& Minimap_Marker_Vector(){static auto v=Make();return v;}
void Destroy_Minimap_Marker_Storage(){Destroy_Render_Pointer_Vector(&Minimap_Marker_Vector());}
}
