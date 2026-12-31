#include "game/anim/animation_catalog.hpp"
#include "game/simulation/work_profile.hpp"
#include "game/render/asset_manager_state.hpp"
#include "game/render/model_access.hpp"
#include "game/render/model_animations.hpp"
#include "game/render/model_class.hpp"
#include "game/foundation/path.hpp"
#include "game/foundation/string_case.hpp"
#include "game/leaf/leaf_yi/leaf_api_yi.hpp"
#include "game/leaf/leaf_od/leaf_api_od.hpp"
#include "game/leaf/leaf_iy/leaf_api_iy.hpp"
#include "game/leaf/leaf_f/leaf_f.hpp"
#include "core/hook.hpp"
#include <algorithm>
#include <cstring>
#include <memory>
namespace {
using String_YP=game_stl::String;
struct Type_Link_YP{void* Id;Type_Link_YP* Parent;};
template<class F>F Slot_YP(void* p,std::size_t n){return reinterpret_cast<F>((*static_cast<void***>(p))[n]);}
}
namespace {
struct Load_Context {const char* Filename;const char* Animation;};
void Configure_Model(void* raw,void* result,void* model) {
    const auto& load=*static_cast<Load_Context*>(raw);
    const char* filename=load.Filename;const char* animation_name=load.Animation;
    using namespace leaf;
    // signature from call site 14025ec85: RCX receiver only; slot 4 returns
    // the engine type chain (alRenderable / alHModel).
    auto* type=Slot_YP<Type_Link_YP*(*)(void*)>(model,4)(model);
    while(type && type!=engine::graphics::Hierarchy_Type<Type_Link_YP>()) type=type->Parent;
    if(!type) return;
    engine::simulation::Work_Profile::Span cost(engine::simulation::Work_Profile::AssetAnims);
    char drive[256],directory[256],base[256],extension[256],path[256],name[256];
    foundation::Split_Path(filename,drive,directory,base,extension);
    if(animation_name) foundation::Split_Path(animation_name,nullptr,nullptr,base,nullptr);
    std::memcpy(extension,"ALA",4);
    for(std::uint32_t category=0;category<0x77;++category) {
        const auto& source=engine::animation::Animation_Group_Names()[category];
        String_YP copy;
        copy.Pointer=nullptr; copy.Size=0; copy.Capacity=0;
        const auto tidy=[](String_YP* p){game_stl::Tidy(p);};
        std::unique_ptr<String_YP,decltype(tidy)> copied(&copy,tidy);
        const auto length=source.Size;
        if(length<16) { std::memcpy(copy.Buffer,source.c_str(),16); copy.Capacity=15; }
        else {
            copy.Capacity=std::min(length|15ull,0x7fffffffffffffffull);
            copy.Pointer=static_cast<char*>(game_stl::Allocate_Bytes(copy.Capacity+1));
            std::memmove(copy.Pointer,source.c_str(),length+1);
        }
        copy.Size=length;
        std::uint8_t keep_going=1;
        std::uint32_t number=0;
        do {
            Format_Narrow_Unbounded_Flagged_IY(name,"%s_%s_%02d",base,copy.c_str(),number);
            foundation::Make_Path(path,drive,directory,name,extension);
            void* animation=Find_Animation_By_Name_OD(*engine::graphics::Asset_Manager_Field<void*>(),path);
            if(!animation) {
                keep_going=static_cast<std::uint8_t>(Load_Asset_File_YI(*engine::graphics::Asset_Manager_Field<void*>(),path));
                if(keep_going==1) animation=Find_Animation_By_Name_OD(*engine::graphics::Asset_Manager_Field<void*>(),path);
            }
            if(animation) {
                foundation::Uppercase(name);
                leaf_fb::Forward_Text_To_Object_B0(result,animation,static_cast<std::int32_t>(category),number,name);
            }
            ++number;
        } while(keep_going==1);
        // copied releases the current name on normal completion or unwind.
    }
}
}
namespace leaf {
void* Load_Model_Animations_YP(const char* filename,const char* animation_name) {
    engine::simulation::Work_Profile::Span cost(engine::simulation::Work_Profile::AssetModel);
    Load_Context context{filename,animation_name};
    return engine::graphics::Construct_Configured_Model(&context,[](void* raw)->void* {
        return Find_Load_Model_YI(*engine::graphics::Asset_Manager_Field<void*>(),static_cast<Load_Context*>(raw)->Filename);
    },Configure_Model);
}
REIMPL_REPLACE(0x14025ec10,leaf::Load_Model_Animations_YP);
}
