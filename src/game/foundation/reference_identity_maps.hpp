#pragma once
#include "identity_map.hpp"
namespace foundation {
// Serialized save/load ownership. Accessors lazily construct valid native maps;
// unpublished construction can throw and never exposes partial map resources.
IdentityMap& live_reference_fixup_map(bool alternate);
IdentityMap& saved_reference_identity_map(bool alternate);
const IdentityMap* peek_reference_identity_map(bool saved,bool alternate) noexcept;
void initialize_primary_live_identity_map();
void initialize_alternate_live_identity_map();
void initialize_primary_saved_identity_map();
void initialize_alternate_saved_identity_map();
void destroy_primary_live_identity_map() noexcept;
void destroy_alternate_live_identity_map() noexcept;
void destroy_primary_saved_identity_map() noexcept;
void destroy_alternate_saved_identity_map() noexcept;
}
