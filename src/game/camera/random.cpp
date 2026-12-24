#include "random.hpp"
#include "game/foundation/random_hash.hpp"
#include <stdexcept>
namespace engine::camera {
namespace {
std::uint32_t state=0xf0f0f0f0u;
std::uint32_t* active=&state;
struct Legacy_Scope {
    std::uint32_t* Previous=active;
    std::uint32_t& Borrowed;
    explicit Legacy_Scope(std::uint32_t& legacy):Borrowed(legacy){Borrowed=*Previous;active=&Borrowed;}
    ~Legacy_Scope(){*Previous=Borrowed;active=Previous;}
    Legacy_Scope(const Legacy_Scope&)=delete;
    Legacy_Scope& operator=(const Legacy_Scope&)=delete;
};
}
std::uint32_t& Random_State() noexcept {return *active;}
bool Invoke_Legacy_Cinematic(std::uint32_t& legacy,void* self,void* mode,void* objects,Legacy_Cinematic_Entry entry) {
    if(!entry)throw std::invalid_argument("Missing retained cinematic entry");
    Legacy_Scope scope(legacy);
    return entry(self,mode,objects);
}
void Reset_Cinematic_Random() noexcept {Random_State()=0xf0f0f0f0u;}
std::array<float,7> Build_Noise_Parameters(float strength,float distance,std::int32_t ticks) {
    const auto noise=foundation::random_integer(&Random_State(),0,100);
    const float amplitude=(strength*500.0f)/distance,roll=(strength*30.0f)/distance;
    const float frequency=(static_cast<float>(ticks)*strength)*11.0f;
    return {frequency,static_cast<float>(noise)/50.0f,amplitude,amplitude,roll,0.0f,0.25f};
}
}
