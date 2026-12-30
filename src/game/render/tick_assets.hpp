#pragma once
#include "frame_tape.hpp"

namespace engine::graphics {
class Hierarchy_Model;
namespace frames {
inline thread_local bool tick_assets=false;
unsigned long long Device_Generation() noexcept;

// The visibility owner supplies the exact scene, birth, epoch, membership
// and paid sequence. Only these immutable payloads go onto display tapes.
// Clearing a publication cannot retire an in-flight tape or ACT proxy.
struct Paid_Assets {
    IDirect3DDevice9* device=nullptr;
    unsigned long long generation=0,revision=0;
    std::shared_ptr<void> geometry,material;
    bool Attach(Tape& t) const noexcept {
        if (!device || device!=t.device || !generation || generation!=t.generation ||
            !geometry || !material || revision!=resource_revision ||
            t.tick_geometry || t.tick_material) return false;
        if (!t.Publishing_Assets()) {
            const auto* prior=t.View_Assets();
            if (!prior || prior->tick_geometry!=geometry || prior->tick_material!=material) return false;
        }
        t.tick_geometry=geometry;
        t.tick_material=material;
        return true;
    }
};

class Asset_Writer {
    Paid_Assets pending;
    unsigned parts=0,skipped=0,lists=0,values=0;
    long long elapsed=0;
public:
    void Begin() noexcept;
    void Observe(const Hierarchy_Model& model) noexcept;
    void Publish(Paid_Assets& out,unsigned long long sequence,unsigned frame) noexcept;
};
}
}
