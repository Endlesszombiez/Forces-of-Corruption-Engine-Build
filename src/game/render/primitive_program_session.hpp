#pragma once
#include <windows.h>
#include <cstdint>

class alD3dEffect;
namespace engine::graphics::programs {
struct Session;
inline thread_local unsigned mode=0;
class Bucket {
    Session* previous;
public:
    explicit Bucket(unsigned pass) noexcept;
    ~Bucket();
    Bucket(const Bucket&)=delete;
};
// Only the paired, pooled 24-byte primitive draw can opt in. A barrier
// inside the range must not lose the choice of how to close its pass.
class Draw {
    Session* session=nullptr;
    unsigned kind=0;
    const alD3dEffect* owner=nullptr;
    enum class Action { Native, Learn, Check, Replay } action=Action::Native;
    HRESULT begin=S_OK;
    bool clean=false;
public:
    Draw()=default;
    Draw(const Draw&)=delete;
    HRESULT Begin(unsigned index,alD3dEffect* effect);
    HRESULT End(alD3dEffect* effect);
    void Finish(alD3dEffect* effect,HRESULT status) noexcept;
    ~Draw();
};
}
