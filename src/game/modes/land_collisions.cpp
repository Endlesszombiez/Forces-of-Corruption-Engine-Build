#include "land_collisions.hpp"
#include "core/hook.hpp"
#include "game/leaf/leaf_wn/leaf_api_wn.hpp"
#include "game/statics/msvc_stl.hpp"
#include <array>
#include <stdexcept>

namespace engine::modes {
namespace {
using Kind=Collision_Kind;
// Primary dispatch starts at +0. The diagnostic interface at +0x10 has
// its own deleting thunk and node factory. Only registered fork code runs.
struct Tables {
    std::array<void*,17> Primary;
    std::array<void*,2> Diagnostics;
};
template<int Value> float Cost(void*) {return float(Value);}
void* Method(std::uintptr_t id) {
    switch(id) {
        case 0x140684650:return reinterpret_cast<void*>(Cost<2>);
        case 0x1406873e0:return reinterpret_cast<void*>(Cost<3>);
        case 0x140687e80:return reinterpret_cast<void*>(Cost<4>);
    }
    if(auto* fn=reimpl::native_entry::Registered_Routine(id))return fn;
    throw std::logic_error("Missing land collision method");
}
Tables Resolve(std::array<std::uintptr_t,17> primary,std::array<std::uintptr_t,2> diagnostics) {
    Tables tables{};
    for(unsigned i=0;i<primary.size();++i)tables.Primary[i]=Method(primary[i]);
    for(unsigned i=0;i<diagnostics.size();++i)tables.Diagnostics[i]=Method(diagnostics[i]);
    return tables;
}
template<Kind K,std::size_t Size>
void* Delete(void* self,std::uint32_t flags) {
    Install_Collision_Tables(self,K);
    leaf::Destroy_Collision_WN(self);
    if(flags&1)game_stl::Game_Delete(self,Size);
    return self;
}
REIMPL_REPLACE(0x14067e210,(Delete<Kind::Moving_Pair,0xc0>));
REIMPL_REPLACE(0x140683570,(Delete<Kind::Moving_Stopped,0x88>));
REIMPL_REPLACE(0x1406864b0,(Delete<Kind::Stopped_Pair,0x88>));
REIMPL_REPLACE(0x140687a90,(Delete<Kind::Terrain,0x80>));
}
void Install_Collision_Tables(void* object,Collision_Kind kind) {
    static Tables tables[]{
        Resolve({0x1405c6110,0x1405c7d10,0x14017dc70,0x14001fa90,0x1405c80d0,0x14013b7d0,
                 0x14035deb0,0x14042c630,0x1405c78e0,0x14017d070,0x14013b7d0,0x14013b7d0,
                 0x1405c7700,0x1405c7d90,0x1405c7930,0x14013b7d0,0x14017dc70},{0x1405c6100,0x14017d070}),
        Resolve({0x14067e210,0x1405c7d10,0x14017dc70,0x1406814f0,0x140682d00,0x140680ec0,
                 0x140680ce0,0x140680c40,0x140680d00,0x14001fc30,0x1406811c0,0x140680ed0,
                 0x1405c7700,0x140681210,0x140680f20,0x140680ef0,0x14067ee60},{0x14067e204,0x14067ea00}),
        Resolve({0x140683570,0x1405c7d10,0x14017dc70,0x140684cf0,0x140684f90,0x1406849f0,
                 0x140684650,0x1406845c0,0x140684660,0x14018ced0,0x14017dc70,0x140684a00,
                 0x1405c7700,0x140684be0,0x140684a20,0x14013b7d0,0x14017dc70},{0x140683560,0x140683ea0}),
        Resolve({0x1406864b0,0x1405c7d10,0x14017dc70,0x140687570,0x1405c80d0,0x1406873f0,
                 0x1406873e0,0x140686f80,0x1405c78e0,0x14018cec0,0x14013b7d0,0x14013b7d0,
                 0x1405c7700,0x1406874c0,0x140687400,0x14013b7d0,0x14017dc70},{0x1406864a4,0x140686ae0}),
        Resolve({0x140687a90,0x1405c7d10,0x14017dc70,0x140687ea0,0x140687ff0,0x1406873f0,
                 0x140687e80,0x14042c630,0x1405c78e0,0x14018ceb0,0x140687e90,0x14013b7d0,
                 0x1405c7700,0x1406874c0,0x140687400,0x14013b7d0,0x14017dc70},{0x140687a84,0x140687d70})
    };
    auto& table=tables[static_cast<unsigned>(kind)];
    *static_cast<void***>(object)=table.Primary.data();
    *reinterpret_cast<void***>(static_cast<char*>(object)+0x10)=table.Diagnostics.data();
}
}
