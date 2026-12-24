#include "saved_pointer_diagnostics.hpp"
#include "reference_fixup_runtime.hpp"
#include "identity_map.hpp"
#include <cstdlib>
#include <stdexcept>
namespace foundation {
namespace {
constinit Save_Pointer_Links lists[2]{};
constinit bool exit_registered[2]{};
void Destroy(bool alternate) noexcept{auto& list=lists[alternate];if(list.First)game_stl::Free_Storage(&list);else list={};}
}
Save_Pointer_Links& saved_pointer_links(bool alternate){
    if(!exit_registered[alternate]){
        const auto result=alternate?register_alternate_pointer_links_exit():register_primary_pointer_links_exit();
        if(result)throw std::runtime_error("Saved pointer diagnostic exit registration failed");
    }
    return lists[alternate];
}
void clear_saved_pointer_linkage(){
    const bool alternate=reference_fixup_mode();auto& list=saved_pointer_links(alternate);list.Last=list.First;
    clear_identity_map(&saved_reference_identity_map(alternate));
}
void test_saved_pointer_linkage(){
    const bool initial_mode=reference_fixup_mode();auto& selected=saved_pointer_links(initial_mode);
    auto* first=selected.First;auto* last=selected.Last;
    for(std::uint32_t index=0;static_cast<std::int32_t>(index)<static_cast<std::int32_t>(first?last-first:0);++index){
        const auto record=first[index];
        // Membership intentionally uses the current mode, not initial_mode.
        if(!contains_saved_identity(record.Object)){
            report_saved_pointer_linkage_miss(initial_mode,record);
            first=selected.First;last=selected.Last;
        }
    }
    // Printing may switch mode and reallocate either list. Preserve the cached
    // selected begin for same-mode reset and re-read the other begin otherwise.
    const bool final_mode=reference_fixup_mode();auto& target=saved_pointer_links(final_mode);
    target.Last=initial_mode==final_mode?first:target.First;
    clear_identity_map(&saved_reference_identity_map(final_mode));
}
void destroy_primary_pointer_links() noexcept{Destroy(false);}
void destroy_alternate_pointer_links() noexcept{Destroy(true);}
std::int32_t register_primary_pointer_links_exit(){const auto result=std::atexit(destroy_primary_pointer_links);if(!result)exit_registered[0]=true;return result;}
std::int32_t register_alternate_pointer_links_exit(){const auto result=std::atexit(destroy_alternate_pointer_links);if(!result)exit_registered[1]=true;return result;}
}
