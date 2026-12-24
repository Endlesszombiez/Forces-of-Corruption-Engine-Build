#include "property_lists.hpp"
#include "game/leaf/leaf_sv/leaf_api_sv.hpp"
#include "game/leaf/leaf_cy/leaf_api_cy.hpp"
#include "game/leaf/leaf_ry/leaf_api_ry.hpp"
#include <array>
#include <stdexcept>
#include <cstdlib>
#include "core/hook.hpp"

namespace engine::ai {
namespace {
using Table=std::array<void*,8>;
struct Method_Tables { std::array<Table,11> Classes; Table Base; };
void* Native_Method(std::uintptr_t id) {
    for(auto* entry=reimpl::replacements();entry;entry=entry->next) {
        if(entry->va==id) return entry->target;
    }
    throw std::logic_error("Unregistered native property marshaller method");
}
Table Resolve(const std::array<std::uintptr_t,8>& ids) {
    Table table{};
    for(std::size_t i=0;i<table.size();++i) table[i]=Native_Method(ids[i]);
    return table;
}
const Method_Tables& Methods() {
    static const Method_Tables methods=[] {
        Method_Tables result{};
        const std::array<std::array<std::uintptr_t,8>,11> ids{{
        std::array<std::uintptr_t,8>{0x1406bdbb0,0x1407276a0,0x140727b30,0x14001fa90,0x14001fa90,0x140727940,0x14001fa90,0x14013b7d0},
        std::array<std::uintptr_t,8>{0x1406bdbb0,0x140728560,0x140728fd0,0x14001fa90,0x14001fa90,0x1407287a0,0x14001fa90,0x14013b7d0},
        std::array<std::uintptr_t,8>{0x1406bdbb0,0x140728330,0x1407284f0,0x14001fa90,0x14001fa90,0x1407284d0,0x140728310,0x14013b7d0},
        std::array<std::uintptr_t,8>{0x1406bdbb0,0x140729190,0x14001fa90,0x14001fa90,0x14001fa90,0x1406bdbe0,0x14001fa90,0x14013b7d0},
        std::array<std::uintptr_t,8>{0x1406bdbb0,0x14072a170,0x14072a720,0x140729550,0x140729cc0,0x14072a3b0,0x14072a060,0x14017dc70},
        std::array<std::uintptr_t,8>{0x1406bdbb0,0x140726010,0x140726390,0x14001fa90,0x140725c50,0x1406bdbe0,0x14001fa90,0x14017dc70},
        std::array<std::uintptr_t,8>{0x1406bdbb0,0x140726f40,0x1407271f0,0x140726410,0x140726710,0x14001fa90,0x14001fa90,0x14013b7d0},
        std::array<std::uintptr_t,8>{0x1406bdbb0,0x140727c40,0x14001fa90,0x14001fa90,0x14001fa90,0x1406bdbe0,0x14001fa90,0x14013b7d0},
        std::array<std::uintptr_t,8>{0x1406bdbb0,0x140727cd0,0x14001fa90,0x14001fa90,0x14001fa90,0x1406bdbe0,0x14001fa90,0x14013b7d0},
        std::array<std::uintptr_t,8>{0x1406bdbb0,0x140727d30,0x140728000,0x14001fa90,0x14001fa90,0x140727fb0,0x14001fa90,0x14017dc70},
        std::array<std::uintptr_t,8>{0x14072aa90,0x14072b940,0x14072bf80,0x14001fa90,0x14072aad0,0x14072bee0,0x14072af80,0x14013b7d0},
        }};
        for(std::size_t i=0;i<ids.size();++i) result.Classes[i]=Resolve(ids[i]);
        result.Base=Resolve({0x1406bdbb0,0x14001fa90,0x14001fa90,0x14001fa90,0x14001fa90,0x1406bdbe0,0x14001fa90,0x14013b7d0});
        result.Base[1]=reinterpret_cast<void*>(&::_purecall);
        return result;
    }();
    return methods;
}
void* contrast_instance=nullptr;
std::uint8_t estimate_mode=0;
struct Marshaller { void* const* Vtable; std::uint64_t Cache; };
static_assert(sizeof(Marshaller)==0x10 && offsetof(Marshaller,Cache)==8);
struct Lists {
    game_stl::Vector<void*> Values[3]{};
    ~Lists() { for(int i=2;i>=0;--i) if(Values[i].First) game_stl::Free_Storage(&Values[i]); }
};
Lists& Storage() { static Lists lists; return lists; }
struct Marshallers {
    std::array<Marshaller,11> Objects{};
    Marshallers() {
        const auto& methods=Methods();
        for(std::size_t i=0;i<Objects.size();++i) Objects[i].Vtable=methods.Classes[i].data();
        leaf::Construct_Contrast_Marshaller_CY(&Objects[10]);
    }
    ~Marshallers() {
        // Inverse of the original marshaller atexit registration chronology.
        for(auto i:{7u,3u,9u,8u,0u,5u,4u,6u,1u,10u,2u}) {
            if(i==10) leaf::Reset_Instantiation_Marshaller_RY(&Objects[i]);
            else Objects[i].Vtable=Methods().Base.data();
        }
    }
};
Marshallers& Objects() {
    // Register list cleanup first, even when a marshaller getter is the first caller.
    (void)Storage();
    static Marshallers objects; return objects;
}
void Append(game_stl::Vector<void*>& list,void* value) {
    if(list.Last==list.End) leaf::Insert_Qword_SV(&list,list.Last,&value);
    else *list.Last++=value;
}
std::int32_t Register_Lists_Lifetime() { (void)Storage();return 0; }
template<Property_Marshaller Kind> std::int32_t Register_Marshaller_Lifetime() { (void)Property_Marshaller_Object(Kind);return 0; }
void Initialize_Contrast_Lifetime() { (void)Property_Marshaller_Object(Property_Marshaller::Contrast); }
void Destroy_Contrast_Global() { leaf::Reset_Instantiation_Marshaller_RY(Property_Marshaller_Object(Property_Marshaller::Contrast)); }
}
game_stl::Vector<void*>* Property_Lists() { return Storage().Values; }
void Initialize_Property_Lists() {
    auto* lists=Property_Lists();
    if((reinterpret_cast<std::uintptr_t>(lists[0].Last)-reinterpret_cast<std::uintptr_t>(lists[0].First)) & ~std::uintptr_t{7}) return;
    auto& objects=Objects().Objects;
    for(auto i:{1u,2u,3u,4u,5u,6u,7u,10u,8u}) Append(lists[0],&objects[i]);
    for(auto i:{1u,3u,4u,0u,6u,10u,9u}) Append(lists[2],&objects[i]);
    for(auto i:{1u,4u,0u,3u,6u,10u,9u}) Append(lists[1],&objects[i]);
}
void Shutdown_Property_Lists() noexcept {
    auto* lists=Property_Lists();
    for(int i=2;i>=0;--i) if(lists[i].First) game_stl::Free_Storage(&lists[i]);
}
void* Property_Marshaller_Object(Property_Marshaller kind) { return &Objects().Objects[static_cast<unsigned>(kind)]; }
void* Restore_Property_Marshaller(Property_Marshaller kind) {
    auto& object=Objects().Objects[static_cast<unsigned>(kind)];
    object.Vtable=Methods().Base.data();
    return const_cast<void*>(static_cast<const void*>(Methods().Base.data()));
}
const void* Instantiation_Marshaller_Base_Table() { return Methods().Base.data(); }
const void* Contrast_Marshaller_Table() { return Methods().Classes[10].data(); }
void*& Contrast_Marshaller_Instance_Storage() noexcept { return contrast_instance; }
void* Contrast_Marshaller_Instance() { (void)Objects();return contrast_instance; }
std::uint8_t& Property_Estimate_Mode() noexcept { return estimate_mode; }
void* Delete_Instantiation_Marshaller(void* self,std::uint32_t flags) {
    *static_cast<const void**>(self)=Instantiation_Marshaller_Base_Table();
    if(flags&1) game_stl::Game_Delete(self,0x10);
    return self;
}
}
REIMPL_REPLACE(0x1406bdbb0,engine::ai::Delete_Instantiation_Marshaller);
REIMPL_REPLACE(0x14001c930,engine::ai::Register_Lists_Lifetime);
REIMPL_REPLACE(0x14001ca60,engine::ai::Initialize_Contrast_Lifetime);
REIMPL_REPLACE(0x1407f9330,engine::ai::Destroy_Contrast_Global);
REIMPL_REPLACE(0x14001ca50,(engine::ai::Register_Marshaller_Lifetime<engine::ai::Property_Marshaller::Budget>));
REIMPL_REPLACE(0x14001ca80,(engine::ai::Register_Marshaller_Lifetime<engine::ai::Property_Marshaller::FreeStore>));
REIMPL_REPLACE(0x14001ca90,(engine::ai::Register_Marshaller_Lifetime<engine::ai::Property_Marshaller::Hero>));
REIMPL_REPLACE(0x14001caa0,(engine::ai::Register_Marshaller_Lifetime<engine::ai::Property_Marshaller::Plan>));
REIMPL_REPLACE(0x14001cab0,(engine::ai::Register_Marshaller_Lifetime<engine::ai::Property_Marshaller::Production>));
REIMPL_REPLACE(0x14001cac0,(engine::ai::Register_Marshaller_Lifetime<engine::ai::Property_Marshaller::Reinforcement>));
REIMPL_REPLACE(0x14001cad0,(engine::ai::Register_Marshaller_Lifetime<engine::ai::Property_Marshaller::Survival>));
REIMPL_REPLACE(0x14001cae0,(engine::ai::Register_Marshaller_Lifetime<engine::ai::Property_Marshaller::TacticalBuild>));
REIMPL_REPLACE(0x14001caf0,(engine::ai::Register_Marshaller_Lifetime<engine::ai::Property_Marshaller::TechTree>));
REIMPL_REPLACE(0x14001cb00,(engine::ai::Register_Marshaller_Lifetime<engine::ai::Property_Marshaller::TerrainType>));
