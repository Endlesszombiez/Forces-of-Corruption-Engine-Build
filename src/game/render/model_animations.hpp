#pragma once
#include "game/render/ref_count.hpp"
#include "game/statics/msvc_stl.hpp"
namespace engine::graphics {
// ModelAnimsListClass: native four-slot reference-counted lifetime, with the
// same119 group records used by publication and playback in the full engine.
class Model_Animations final:public RefCountClass {
public:
    Model_Animations() noexcept=default;
    ~Model_Animations() override;
    static void* operator new(std::size_t);
    static void operator delete(void*) noexcept;
    game_stl::Vector<void*> Animations[119]{};
    game_stl::Vector<std::uint32_t> Ids[119]{};
};
static_assert(sizeof(Model_Animations)==0x1660);
static_assert(offsetof(Model_Animations,Animations)==0x10);
static_assert(offsetof(Model_Animations,Ids)==0xb38);
}
namespace leaf_fb {
void Forward_Text_To_Object_B0(void*,void*,std::int32_t,std::uintptr_t,const char*);
}
namespace leaf {
std::int64_t Object_Model_Animation_Count(void*,std::int32_t);
// Preserve the caller's recovered EAX interpretation while sharing native count.
template<class R>R Object_Model_Animation_Count_As(void* p,std::int32_t group){return static_cast<R>(Object_Model_Animation_Count(p,group));}
std::int32_t Get_Int_From_Table24(void*,std::int32_t,std::uint32_t);
}
