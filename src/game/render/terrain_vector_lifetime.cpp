#include "terrain_vector_lifetime.hpp"
#include "terrain_patch.hpp"
#include <new>
namespace engine::graphics {
namespace {
// Distinct native RTTI and one-slot deleting-destructor tables replace the
// three legacy instantiations. Arrays contain trivial, non-owning elements;
// patch cleanup owns the passes themselves, before releasing vector storage.
template<class T,unsigned Kind>class Compatibility_Vector final:public foundation::OwnedTrivialVector<T> {
public:
 ~Compatibility_Vector()override=default;
 static void operator delete(void* p)noexcept{foundation::Deallocate_Sized(p,sizeof(Compatibility_Vector));}
};
static_assert(sizeof(Compatibility_Vector<Terrain_Layer_Pass*,0>)==0x18&&sizeof(Compatibility_Vector<Terrain_Layer_Pass*,1>)==0x18&&sizeof(Compatibility_Vector<Terrain_Height_Range,2>)==0x18&&sizeof(Compatibility_Vector<Terrain_Patch*,3>)==0x18);
template<class T,unsigned Kind>void Destroy(void* object){
 auto* old=static_cast<DynamicVectorClass<T>*>(object);auto* elements=old->Vector;const int count=old->ActiveCount,capacity=old->VectorMax,allocated=old->IsAllocated;
 auto* vector=::new(object)Compatibility_Vector<T,Kind>;
 vector->Vector=elements;vector->ActiveCount=count;vector->VectorMax=capacity;vector->IsAllocated=allocated;vector->Clear();
}
template<class T,unsigned Kind>void* Delete(void* object,std::uint32_t flags){Destroy<T,Kind>(object);if(flags&1)foundation::Deallocate_Sized(object,0x18);return object;}
}
void Destroy_Terrain_Renderer_Patch_Vector(void* p){Destroy<Terrain_Patch*,3>(p);}
void* Delete_Terrain_Renderer_Patch_Vector(void* p,std::uint32_t f){return Delete<Terrain_Patch*,3>(p,f);}
void Destroy_Terrain_Pass_Vector(void* p){Destroy<Terrain_Layer_Pass*,0>(p);}
void Destroy_Terrain_Dual_Vector(void* p){Destroy<Terrain_Layer_Pass*,1>(p);}
void Destroy_Terrain_Height_Vector(void* p){Destroy<Terrain_Height_Range,2>(p);}
void* Delete_Terrain_Pass_Vector(void* p,std::uint32_t f){return Delete<Terrain_Layer_Pass*,0>(p,f);}
void* Delete_Terrain_Dual_Vector(void* p,std::uint32_t f){return Delete<Terrain_Layer_Pass*,1>(p,f);}
void* Delete_Terrain_Height_Vector(void* p,std::uint32_t f){return Delete<Terrain_Height_Range,2>(p,f);}
}
REIMPL_REPLACE(0x1401b9b50,engine::graphics::Destroy_Terrain_Pass_Vector);
REIMPL_REPLACE(0x1401b9ae0,engine::graphics::Destroy_Terrain_Dual_Vector);
REIMPL_REPLACE(0x1401b9bc0,engine::graphics::Destroy_Terrain_Height_Vector);
REIMPL_REPLACE(0x1401b9c70,engine::graphics::Delete_Terrain_Pass_Vector);
REIMPL_REPLACE(0x1401b9c30,engine::graphics::Delete_Terrain_Dual_Vector);
REIMPL_REPLACE(0x1401b9cb0,engine::graphics::Delete_Terrain_Height_Vector);

REIMPL_REPLACE(0x140194590,engine::graphics::Destroy_Terrain_Renderer_Patch_Vector);
REIMPL_REPLACE(0x140194600,engine::graphics::Delete_Terrain_Renderer_Patch_Vector);
