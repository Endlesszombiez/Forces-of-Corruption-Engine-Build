#include "game/application/executable_access.hpp"
#include "game/foundation/utf8.hpp"
#include <memory>
namespace engine::application
{
namespace
{
struct Release_Verifier
{
    void operator()(Access_Verifier *object) const noexcept
    {
        if (object)
            object->Table->Release(object);
    }
};
struct Release_String
{
    void operator()(OLECHAR *value) const noexcept { SysFreeString(value); }
};
} // namespace
Executable_Access_Result Query_Executable_Access(Access_Verifier &verifier, std::string_view path)
{
    const auto wide = foundation::UTF8_To_Wide(path);
    std::unique_ptr<OLECHAR, Release_String> executable(SysAllocString(wide.c_str()));
    Executable_Access_Result result;
    // Original calls the service even when SysAllocString returns null.
    result.Result = verifier.Table->Verify_Access(&verifier, executable.get(), &result.Has_Access);
    result.Invoked = true;
    result.Allowed = result.Has_Access != FALSE;
    return result;
}
Executable_Access_Result Verify_Executable_Access()
{
    Access_Verifier *object = nullptr;
    const HRESULT created =
        CoCreateInstance(Executable_Access_Id, nullptr, CLSCTX_INPROC_SERVER, Executable_Access_Id,
                         reinterpret_cast<void **>(&object));
    std::unique_ptr<Access_Verifier, Release_Verifier> verifier(object);
    // Exact S_OK, not SUCCEEDED: retain recovered optional-service policy.
    if (created != S_OK || !verifier)
        return {};
    char path[272]{};
    if (!GetModuleFileNameA(nullptr, path, 260))
        return {};
    return Query_Executable_Access(*verifier, path);
}
} // namespace engine::application
