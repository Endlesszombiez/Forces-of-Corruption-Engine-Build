#pragma once
#include <atomic>
#include <cstring>
#include <cstdint>
#include <memory>

struct IUnknown;

namespace engine::graphics::programs { class Program; }
namespace engine::graphics::materials {
// Match the precise native table without calling mod callbacks during Seal.
struct Table {
    std::atomic<const void*> registered{nullptr};
    static const void* Read(const void* object) noexcept {
        const void* result=nullptr;
        if (object) std::memcpy(&result,object,sizeof result);
        return result;
    }
    void Register(const void* object) noexcept {
        registered.store(Read(object),std::memory_order_relaxed);
    }
    bool Matches(const void* object) const noexcept {
        auto table=registered.load(std::memory_order_relaxed);
        return table && Read(object)==table;
    }
};
inline Table instance,effect,texture2d,cube,d3dx,mesh_asset;

// Called only by the paid owner walk. The page holds numeric tags, values
// and texture pins. No effect instances, parameter handles or task pointers.
std::shared_ptr<void> New_Tick_Page() noexcept;
unsigned Publish_Tick_List(void* page,const void* renderer,unsigned& slot) noexcept;

// Check the immutable tick catalogue before accepting a pixel-only write.
bool Excludes_Texture(const void* page,IUnknown* target) noexcept;

// ACT-only references into the sealed material arena. The graphics
// thread sees only the resulting device state and independently pinned mesh.
void* Native_Group(void* renderer) noexcept;
bool Rigid_Material(const void* renderer,const void* asset) noexcept;
struct Numeric_Run;
struct Run {
    Numeric_Run* numeric=nullptr;
    void* previous=nullptr;
    unsigned inherited=0;
    programs::Program* commit=nullptr;
    unsigned Begin(void* renderer,void* context,void* constants);
};

class Frame {
    struct Storage;
    Storage* storage=nullptr;
    unsigned long long serial=0;
public:
    Frame()=default;
    Frame(const Frame&)=delete;
    Frame& operator=(const Frame&)=delete;
    ~Frame();
    void Bind(void*& renderer,unsigned long long id,unsigned hint=0,bool background=false) noexcept;
};
}
