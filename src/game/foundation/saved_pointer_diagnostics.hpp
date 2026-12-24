#pragma once
#include "game/statics/msvc_stl.hpp"
namespace foundation {
struct Save_Pointer_Link {const char* File;std::uint32_t Line,Padding;std::uint64_t Object;};
static_assert(sizeof(Save_Pointer_Link)==24 && offsetof(Save_Pointer_Link,Object)==16);
using Save_Pointer_Links=game_stl::Vector<Save_Pointer_Link>;
// Records own neither source filenames nor saved objects. No append consumer was
// found in the recovered executable; retain real scanning and storage lifecycle.
Save_Pointer_Links& saved_pointer_links(bool alternate);
void test_saved_pointer_linkage();
void clear_saved_pointer_linkage();
void destroy_primary_pointer_links() noexcept;
void destroy_alternate_pointer_links() noexcept;
std::int32_t register_primary_pointer_links_exit();
std::int32_t register_alternate_pointer_links_exit();
void report_saved_pointer_linkage_miss(bool alternate,const Save_Pointer_Link& record);
}
