#pragma once
#include <windows.h>
namespace engine::graphics {
// These services take explicit limits; legacy adapters still own quality reads.
HRESULT Prepare_Loaded_Effect(void* owner,int maximum,int water_level) noexcept;
// Clone failure and name allocation failure preserve the destination. After
// commit, preparation failure leaves the new resource with empty selection/cache.
HRESULT Clone_Effect_Resource(void* owner,const void* source,int maximum,int water_level) noexcept;
// Successful missing/invalid input uses the recovered solid-color fallback.
// Failures before publication preserve the current resource. A preparation
// failure after publication retains the new resource with empty selection/cache.
struct Effect_Load_Options {
    int Maximum=3;
    int Water_Level=0;
    void (*Diagnostic)(void*,const char*) noexcept=nullptr;
    void* Diagnostic_Context=nullptr;
};
HRESULT Load_Effect_File(void* owner,const char* name,const char* path,void* context,
    const Effect_Load_Options& options) noexcept;
}
