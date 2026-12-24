#include "reference_identity_maps.hpp"
#include <cstdlib>
#include <stdexcept>
namespace foundation {
namespace {
enum class Phase:unsigned char {Cold,Constructing,Ready};
struct Owner {IdentityMap Map;Phase State;};
constinit Owner owners[4]{};
using Exit=void(*)();
constinit const Exit exits[]{destroy_primary_live_identity_map,destroy_alternate_live_identity_map,destroy_primary_saved_identity_map,destroy_alternate_saved_identity_map};
IdentityMap& Acquire(unsigned index,bool explicit_initializer){
    auto& owner=owners[index];
    if(owner.State==Phase::Constructing)throw std::logic_error("Recursive reference identity-map initialization");
    if(owner.State==Phase::Ready){
        // A late/repeated initializer must preserve registrations already used
        // by native callers. Explicit invocations still register a real exit.
        if(explicit_initializer && std::atexit(exits[index]))throw std::runtime_error("Reference identity-map exit registration failed");
        return owner.Map;
    }
    owner.State=Phase::Constructing;IdentityMap pending{};
    try {
        Initialize_Identity_Map(&pending);
        // Original startup also registers its exit after the two allocations.
        if(std::atexit(exits[index]))throw std::runtime_error("Reference identity-map exit registration failed");
        owner.Map=pending;owner.State=Phase::Ready;
    }catch(...){
        if(pending.sentinel)Destroy_Identity_Map(&pending);
        owner.State=Phase::Cold;throw;
    }
    return owner.Map;
}
void Destroy(unsigned index) noexcept{
    auto& owner=owners[index];if(owner.State!=Phase::Ready)return;
    Destroy_Identity_Map(&owner.Map);owner.Map={};owner.State=Phase::Cold;
}
}
IdentityMap& live_reference_fixup_map(bool alternate){return Acquire(alternate?1:0,false);}
IdentityMap& saved_reference_identity_map(bool alternate){return Acquire(alternate?3:2,false);}
const IdentityMap* peek_reference_identity_map(bool saved,bool alternate) noexcept{
    const auto& owner=owners[(saved?2:0)+(alternate?1:0)];return owner.State==Phase::Ready?&owner.Map:nullptr;
}
void initialize_primary_live_identity_map(){Acquire(0,true);}
void initialize_alternate_live_identity_map(){Acquire(1,true);}
void initialize_primary_saved_identity_map(){Acquire(2,true);}
void initialize_alternate_saved_identity_map(){Acquire(3,true);}
void destroy_primary_live_identity_map() noexcept{Destroy(0);}
void destroy_alternate_live_identity_map() noexcept{Destroy(1);}
void destroy_primary_saved_identity_map() noexcept{Destroy(2);}
void destroy_alternate_saved_identity_map() noexcept{Destroy(3);}
}
