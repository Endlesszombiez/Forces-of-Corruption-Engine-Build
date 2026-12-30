#pragma once
#include <wrl/client.h>
#include <utility>

namespace engine::graphics::frames {
// ACT produces radar and visibility pixels before ACQ. These are explicit
// display inputs with their own timeline. A new reader owns a COM lease
// on the freshly closed surface, not the producer's CPU mapping. The next
// writer must join the reader before LockRect, even for a new simulation tick.
enum class Display_Layer { Unknown, Minimap, Grid, Fog };
struct Display_Writer {
    inline static thread_local const Display_Writer* current=nullptr;
    const void* const wrapper;
    const Display_Layer layer;
    const Display_Writer* prior;
    Display_Writer(const void* object,Display_Layer kind) noexcept :
        wrapper(object),layer(kind),prior(std::exchange(current,this)) {}
    Display_Writer(const Display_Writer&)=delete;
    ~Display_Writer() { current=prior; }
    static Display_Layer Kind(const void* object) noexcept {
        return current && object && object==current->wrapper ? current->layer : Display_Layer::Unknown;
    }
};

struct Display_Publication {
    struct Page {
        Microsoft::WRL::ComPtr<IUnknown> surface;
        Display_Layer layer=Display_Layer::Unknown;
    };
    Page pages[16]{};
    unsigned count=0;
    bool invalid=false;
    unsigned long long version=0,selection=0;

    void Add(IUnknown* texture,Display_Layer layer) noexcept {
        if (!texture || layer==Display_Layer::Unknown || count==16) { invalid=true; return; }
        pages[count].surface=texture;
        pages[count++].layer=layer;
    }
    void Publish(Display_Publication& writer,unsigned long long closed,unsigned long long selected) noexcept {
        *this=std::exchange(writer,Display_Publication{});
        version=closed;
        selection=selected;
    }
    const char* Check(const Display_Publication& old,unsigned long long closed,
                      unsigned long long selected) const noexcept {
        if (old.invalid || invalid) return "body_writer";
        if (selection!=old.selection || selected!=selection) return "body_grid_swap";
        if (closed!=version || version<old.version || version-old.version!=count) return "body_version";
        // A simulation tick may also update fog. A second display may
        // refresh a subset, but never a different binding or write order.
        unsigned from=0;
        for (unsigned i=0;i<count;++i) {
            const auto& page=pages[i];
            while (from<old.count && (old.pages[from].surface.Get()!=page.surface.Get() ||
                                      old.pages[from].layer!=page.layer)) ++from;
            if (from==old.count) return "body_binding";
            ++from;
        }
        return nullptr;
    }
};
inline thread_local Display_Publication pending_display;
inline thread_local unsigned long long grid_selection=0;
}
