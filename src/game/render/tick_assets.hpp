#pragma once
#include "frame_tape.hpp"
#include "mesh_batch.hpp"
#include "geometry_inputs.hpp"

namespace engine::graphics {
class Hierarchy_Model;
namespace frames {
unsigned long long Device_Generation() noexcept;

// The visibility owner supplies the exact scene, birth, epoch, membership
// and paid sequence. Only these immutable payloads go onto display tapes.
// Clearing a publication cannot retire an in-flight tape or ACT proxy.
struct Asset_Scene {
    std::uintptr_t layer=0;
    unsigned long long epoch=0,membership=0;
    unsigned birth=0;
    bool operator==(const Asset_Scene&) const noexcept=default;
};

// The sky has its own identity and expiry. Never borrow a main scene
// lease, even when the two scenes use the same device and camera.
struct Paid_Assets;
struct Sky_Assets {
    Asset_Scene scene;
    IDirect3DDevice9* device=nullptr;
    unsigned long long generation=0,revision=0;
    unsigned sync=0,age=0,parts=0,skipped=0;
    std::shared_ptr<const mesh_inputs::Sky_Page> geometry;
    std::shared_ptr<const void> material;
    std::shared_ptr<mesh_batch::Index> routes;
    bool Current(const Asset_Scene& expected,unsigned frame) const noexcept {
        return expected.layer && scene==expected && frame==sync && device && generation &&
            geometry && revision==resource_revision && display_updates.Closed();
    }
    bool Attach(Tape& tape,const Asset_Scene& expected,const Paid_Assets* world=nullptr,
                unsigned long long sequence=0) const noexcept;
};

class Sky_Writer {
    Sky_Assets pending;
    std::shared_ptr<mesh_inputs::Sky_Page> page;
    std::shared_ptr<void> material;
public:
    void Begin(const Sky_Assets&,Asset_Scene,unsigned) noexcept;
    void Observe(const Hierarchy_Model&) noexcept;
    void Publish(Sky_Assets&) noexcept;
};

struct Paid_Assets {
    IDirect3DDevice9* device=nullptr;
    unsigned long long generation=0,revision=0;
    std::shared_ptr<void> geometry,material;
    std::shared_ptr<mesh_batch::Index> batches;
    Asset_Scene scene;
    unsigned sync=0,age=0;
    unsigned parts=0,skipped=0,lists=0,values=0;
    // Keep one immutable catalogue for at most one second of game time.
    // This is never a visibility or task cache. Per-view matches still
    // compare all live descriptor fields, so edits between ticks fall back.
    bool Inherit(const Paid_Assets& prior) noexcept {
        if (!scene.layer || scene!=prior.scene || !sync || sync-1!=prior.sync ||
            !generation || generation!=prior.generation || !device || device!=prior.device ||
            revision!=prior.revision || prior.age>=29 || !prior.geometry || !prior.material ||
            geometry || material || !display_updates.Closed()) return false;
        geometry=prior.geometry;
        material=prior.material;
        batches=prior.batches;
        parts=prior.parts;
        skipped=prior.skipped;
        lists=prior.lists;
        values=prior.values;
        age=prior.age+1;
        return true;
    }
    // An endpoint has no source range and must not create one. The
    // caller has rechecked the live tick and scene after collection.
    const char* Begin_Endpoint(Tape& t,Asset_Scene expected,unsigned long long sequence=0) const noexcept {
        if (!share_assets || !t.serial || t.frame!=sync || !expected.layer || scene!=expected)
            return "identity";
        if (!device || device!=t.device || !generation || generation!=t.generation) return "device";
        if (!geometry || !material || (revision!=resource_revision &&
            !t.previous_movie.Matches(t,sequence,revision,geometry,material))) return "resources";
        if (!display_updates.Closed()) return "mapping";
        if (t.begins!=1 || t.ends || t.malformed || t.rejected || t.source || t.view_source ||
            t.offer || t.world.before || t.endpoint_only || t.tick_geometry || t.tick_material ||
            t.geometry_page || t.material_page) return "tape";
        // Only this fresh endpoint may cross the completed disjoint
        // write. Preserve both source and paid revisions for all reuse.
        t.revision=resource_revision;
        t.previous_movie={};
        t.tick_geometry=geometry;
        t.tick_material=material;
        t.endpoint_only=t.endpoint_open=true;
        return nullptr;
    }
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

inline bool Sky_Assets::Attach(Tape& tape,const Asset_Scene& expected,const Paid_Assets* world,
                               unsigned long long sequence) const noexcept {
    if (!share_assets || !expected.layer || scene!=expected || sync!=tape.frame ||
        !geometry || !device || device!=tape.device || !generation || generation!=tape.generation ||
        !display_updates.Closed() || !tape.serial || tape.begins!=1 || tape.ends ||
        tape.malformed || tape.rejected || tape.source || tape.view_source || tape.offer ||
        tape.world.before || tape.sky_geometry || tape.sky_material || tape.tick_geometry || tape.tick_material) return false;
    if (revision!=resource_revision) {
        // A single completed texture upload cannot modify the sky's index,
        // vertex or declaration buffers. Require the exact preceding pages
        // for BOTH scenes and the same tick, device and generation. Do not
        // consume the receipt or change main-world reuse eligibility.
        const auto& proof=tape.previous_movie;
        if (!world || world->sync!=sync || world->generation!=generation || world->device!=device ||
            world->revision!=revision || !proof.Matches(tape,sequence,revision,world->geometry,world->material) ||
            proof.sky.owner_before(geometry) || geometry.owner_before(proof.sky) || proof.sky.lock()!=geometry)
            return false;
    }
    tape.sky_geometry=geometry;
    // Geometry cannot alias a movie texture. Sky materials require
    // their own COM exclusion scan on this exact page in the source.
    const auto& checked=tape.previous_movie.sky_values;
    if (revision==resource_revision || (material && !checked.owner_before(material) &&
        !material.owner_before(checked) && checked.lock()==material)) tape.sky_material=material;
    return true;
}

class Asset_Writer {
    Paid_Assets pending;
    long long elapsed=0;
public:
    void Begin(const Paid_Assets& prior,Asset_Scene scene,unsigned frame) noexcept;
    bool Collecting() const noexcept { return pending.geometry && !pending.age; }
    void Observe(const Hierarchy_Model& model) noexcept;
    void Publish(Paid_Assets& out,unsigned long long sequence,unsigned frame) noexcept;
};
}
}
