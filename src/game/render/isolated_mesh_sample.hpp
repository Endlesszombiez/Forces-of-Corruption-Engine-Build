#pragma once
// Narrow, explicitly typed eligibility gate for an isolated mesh sample from
// a frozen world slice. Validates scope, lifetime ownership, device/generation/
// frame/serial adjacency, actual single-command chain, destination readiness,
// alpha bounds, compile-time approved command kind and direct geometry pinning
// before invoking any render callback. Does not touch render-target binding.
#include "frame_mesh.hpp"
#include "frame_tape.hpp"
#include "rigid_snapshot.hpp"
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <memory>
#include <new>
#include <type_traits>
#include <utility>

namespace engine::graphics::frames::isolated_sample {

enum class Eligibility : std::uint8_t {
    Ok = 0,
    Unregistered_Command,
    Scope_Not_Open,
    Scope_Already_Open,
    Scope_Contaminated,
    Scope_Whole_Body,
    Empty_World_Scope,
    Duplicate_Record,
    Display_Updates_Open,
    Resource_Revision_Changed,
    Source_Not_Primary,
    Source_Incomplete,
    Source_Mismatch,
    Source_Lifetime_Expired,
    Destination_Self,
    Destination_Missing_Owner,
    Destination_Invalid,
    Device_Mismatch,
    Generation_Mismatch,
    Frame_Mismatch,
    Serial_Not_Adjacent,
    Fp_Controls_Mismatch,
    Chain_Not_Empty,
    Chain_Extra_Commands,
    Chain_Node_Mismatch,
    Alpha_Mismatch,
    Invalid_Alpha,
    Geometry_Not_Pinned,
    Unsafe_Raw_Pointer,
    Invalid_Geometry,
    Invalid_Pose,
    Invalid_Payload,
    Storage_Exhausted,
    Nested_Sample
};

inline constexpr bool Eligible(Eligibility status) noexcept {
    return status == Eligibility::Ok;
}

enum class Command_Kind : std::uint8_t {
    Unknown = 0,
    Isolated_Mesh_Draw = 1
};

// Validates that a Mesh carries only directly owned COM device pins and
// inline-safe metadata, with zero borrowed raw pointers or ambient binds.
inline Eligibility Check_Geometry_Pinned(const Mesh& mesh) noexcept {
    if (mesh.shared || mesh.table || mesh.count || mesh.constants)
        return Eligibility::Unsafe_Raw_Pointer;
    if (!mesh.indices || !mesh.stream || !mesh.declaration ||
        !mesh.change_indices || !mesh.change_stream || mesh.sky || mesh.paid)
        return Eligibility::Geometry_Not_Pinned;
    if (!mesh.stride || mesh.levels < 0 ||
        (mesh.levels > 1 && (mesh.selected < 1 || mesh.selected > mesh.levels)))
        return Eligibility::Invalid_Geometry;
    const auto range = mesh.Geometry();
    if (range.vertices <= 0 || range.triangles <= 0)
        return Eligibility::Invalid_Geometry;
    return Eligibility::Ok;
}

// Concrete compile-time approved draw command for an isolated rigid mesh
// sample. Owns only pinned D3D9 geometry COM interfaces (inside Mesh) and
// pure numeric values; holds zero raw pointers to engine, scene or tape state.
struct Isolated_Mesh_Draw final {
    static constexpr unsigned max_registers = 16;

    Mesh mesh{};
    rigid::Pose pose{};
    float base_alpha = 0.f;
    float constants[max_registers * 4]{};
    unsigned translation_slot = 1;

    Eligibility Validate() const noexcept {
        if (const auto pin = Check_Geometry_Pinned(mesh); !Eligible(pin)) return pin;
        if (!std::isfinite(base_alpha) || !(base_alpha >= 0.f && base_alpha < 1.f))
            return Eligibility::Invalid_Alpha;
        if (mesh.low > max_registers || mesh.high_count > max_registers - mesh.low)
            return Eligibility::Invalid_Payload;
        const unsigned total = mesh.low + mesh.high_count;
        if (!total || translation_slot >= total)
            return Eligibility::Invalid_Payload;
        if (mesh.high_count && (mesh.high_first < mesh.low || mesh.high_first > 256u - mesh.high_count))
            return Eligibility::Invalid_Payload;
        for (unsigned i = 0; i < 4u * total; ++i)
            if (!std::isfinite(constants[i])) return Eligibility::Invalid_Payload;
        if (pose.facing || pose.laser || (pose.id >> 60) == 9 || pose.Fixed_Sky())
            return Eligibility::Invalid_Pose;
        for (unsigned i = 0; i < 12; ++i)
            if (!std::isfinite(pose.previous.row[i]) || !std::isfinite(pose.current.row[i]))
                return Eligibility::Invalid_Pose;
        // Only translation is patched. A turn or scale change needs a
        // different shader contract with room for the full basis.
        for (unsigned i=0;i<12;i+=4)
            if (std::memcmp(pose.previous.row+i,pose.current.row+i,3*sizeof(float)))
                return Eligibility::Invalid_Pose;
        rigid::Matrix probe{};
        if (!pose.Interpolate(base_alpha, probe))
            return Eligibility::Invalid_Pose;
        for (unsigned i = 0; i < 12; ++i)
            if (!std::isfinite(probe.row[i])) return Eligibility::Invalid_Pose;
        return Eligibility::Ok;
    }

    template<class Device>
    HRESULT Submit_At(Device* device, float alpha) const noexcept {
        if (!device || !Eligible(Validate())) return D3DERR_INVALIDCALL;
        if (!std::isfinite(alpha) || !(alpha >= 0.f && alpha < 1.f)) return D3DERR_INVALIDCALL;
        rigid::Matrix world{};
        if (!pose.Interpolate(alpha, world)) return D3DERR_INVALIDCALL;
        alignas(16) float upload[max_registers * 4];
        const unsigned total = mesh.low + mesh.high_count;
        std::memcpy(upload, constants, sizeof(float) * 4u * total);
        upload[4u * translation_slot + 0u] = world.row[3];
        upload[4u * translation_slot + 1u] = world.row[7];
        upload[4u * translation_slot + 2u] = world.row[11];
        return mesh.Submit(device, upload);
    }

    HRESULT operator()(IDirect3DDevice9* device) const noexcept {
        const float alpha = sample_alpha < 0.f ? base_alpha : sample_alpha;
        return Submit_At(device, alpha);
    }
};
static_assert(alignof(Isolated_Mesh_Draw) <= 16);

// Only this concrete payload may enter the isolated range. Never infer a
// command type from a debug label or cast an erased action back to a mesh.
template<class T>
inline constexpr bool is_approved_draw_v =
    std::is_same_v<std::remove_cvref_t<T>,Isolated_Mesh_Draw>;

namespace detail {
inline bool Static_Geometry(const Mesh& mesh,IDirect3DDevice9* device) noexcept {
    auto owned=[device](auto* object) noexcept {
        Microsoft::WRL::ComPtr<IDirect3DDevice9> owner;
        return SUCCEEDED(object->GetDevice(&owner)) && owner.Get()==device;
    };
    if (!owned(mesh.indices.Get()) || !owned(mesh.stream.Get()) || !owned(mesh.declaration.Get()))
        return false;
    D3DINDEXBUFFER_DESC ib{};
    D3DVERTEXBUFFER_DESC vb{};
    if (FAILED(mesh.indices->GetDesc(&ib)) || FAILED(mesh.stream->GetDesc(&vb)) ||
        ((ib.Usage|vb.Usage)&D3DUSAGE_DYNAMIC)) return false;
    const auto width=ib.Format==D3DFMT_INDEX16 ? 2u : ib.Format==D3DFMT_INDEX32 ? 4u : 0u;
    const auto range=mesh.Geometry();
    return width && std::uint64_t(range.vertices)*mesh.stride<=vb.Size &&
           std::uint64_t(range.triangles)*3*width<=ib.Size;
}

// Sole strong owner. The weak reference rejects stale tokens even after
// reuse of the same arena address. The channel must still retain the source
// until the worker joins and the GPU retires. Concurrent Clear is illegal.
class Registered_Command final {
    std::shared_ptr<const Isolated_Mesh_Draw> draw;
public:
    explicit Registered_Command(std::shared_ptr<const Isolated_Mesh_Draw> d) noexcept : draw(std::move(d)) {}
    Registered_Command(const Registered_Command&)=delete;
    Registered_Command(Registered_Command&&) noexcept=default;
    HRESULT operator()(IDirect3DDevice9* device) const noexcept { return (*draw)(device); }
};

inline bool Source_Scope_Contaminated(const Tape& src) noexcept {
    return src.rejected != nullptr || src.malformed || src.uploaded ||
           src.body.open || src.body.sampled || src.view_open || src.endpoint_open ||
           src.movie_command != nullptr || src.sky_pass != nullptr ||
           src.sky_collecting || src.sky_claimed || src.sky_geometry != nullptr ||
           src.sky_material != nullptr || src.sky_uploads != nullptr ||
           src.sky_transform != nullptr ||
           src.result.blocks.compiled != 0 || src.result.blocks.capacity != 0 ||
           src.result.phase.closed != 0;
}

inline bool Valid_Source_Alpha(float alpha) noexcept {
    return std::isfinite(alpha) && alpha >= 0.f && alpha < 1.f;
}

inline bool Valid_Sample_Alpha(float source_alpha, float requested_alpha) noexcept {
    return Valid_Source_Alpha(source_alpha) &&
           std::isfinite(requested_alpha) &&
           requested_alpha > source_alpha && requested_alpha < 1.f;
}

} // namespace detail

class Isolated_World_Recorder;

// Narrow sidecar token minted only by Isolated_World_Recorder::Close after
// compile-time type registration and physical single-command chain proof.
// Holds no live pointers: only a weak_ptr lifetime lease and scalar identities.
class Isolated_Sample_Token {
    friend class Isolated_World_Recorder;

    std::weak_ptr<const Isolated_Mesh_Draw> lease{};
    std::uintptr_t source_tape_id = 0;
    std::uintptr_t device_id = 0;
    std::uintptr_t world_before_id = 0;
    std::uintptr_t command_node_id = 0;
    std::size_t world_bytes = 0;
    unsigned long long generation = 0;
    unsigned long long source_serial = 0;
    unsigned long long revision = 0;
    unsigned frame = 0;
    unsigned controls = 0;
    float source_alpha = -1.f;
    bool sealed = false;

public:
    Isolated_Sample_Token() = default;

    bool Sealed() const noexcept { return sealed; }
    Command_Kind Kind() const noexcept { return sealed ? Command_Kind::Isolated_Mesh_Draw : Command_Kind::Unknown; }
    std::uintptr_t Source_Tape_Id() const noexcept { return source_tape_id; }
    std::uintptr_t Device_Id() const noexcept { return device_id; }
    std::uintptr_t World_Before_Id() const noexcept { return world_before_id; }
    std::uintptr_t Command_Node_Id() const noexcept { return command_node_id; }
    std::size_t World_Bytes() const noexcept { return world_bytes; }
    unsigned long long Generation() const noexcept { return generation; }
    unsigned long long Source_Serial() const noexcept { return source_serial; }
    unsigned long long Revision() const noexcept { return revision; }
    unsigned Frame() const noexcept { return frame; }
    unsigned Controls() const noexcept { return controls; }
    float Source_Alpha() const noexcept { return source_alpha; }
    bool Geometry_Pinned() const noexcept { return sealed && !lease.expired(); }
    bool Lease_Alive() const noexcept { return !lease.expired(); }
};

// Producer-side narrow recorder that opens a world scope on a primary Tape,
// accepts exactly one compile-time approved draw command, closes the world
// scope, proves the physical chain via Last_Reservation, and seals a token.
class Isolated_World_Recorder {
    bool open = false;
    bool recorded = false;
    bool poisoned = false;
    Eligibility error = Eligibility::Ok;
    std::weak_ptr<const Isolated_Mesh_Draw> lease{};
    std::uintptr_t source_tape_id = 0;
    std::uintptr_t device_id = 0;
    std::uintptr_t world_before_id = 0;
    std::uintptr_t payload_id = 0;
    std::size_t before_used = 0;
    std::size_t item_size = 0;
    std::size_t payload_size = 0;
    std::size_t world_bytes = 0;
    std::size_t before_optional = 0;
    std::size_t before_adopted = 0;
    unsigned before_count = 0;
    unsigned before_draws = 0;
    unsigned before_meshes = 0;
    unsigned before_other = 0;
    unsigned long long generation = 0;
    unsigned long long serial = 0;
    unsigned long long revision = 0;
    unsigned frame = 0;
    unsigned controls = 0;
    float source_alpha = -1.f;

    Eligibility Fail(Eligibility reason) noexcept {
        poisoned = true;
        if (error == Eligibility::Ok) error = reason;
        return reason;
    }

public:
    Isolated_World_Recorder() = default;
    Isolated_World_Recorder(const Isolated_World_Recorder&) = delete;
    Isolated_World_Recorder& operator=(const Isolated_World_Recorder&) = delete;

    Eligibility Begin(Tape& src, float alpha) noexcept {
        if (open) return Eligibility::Scope_Already_Open;
        if (src.source || src.view_source || src.endpoint_only)
            return Eligibility::Source_Not_Primary;
        if (!src.device) return Eligibility::Device_Mismatch;
        if (!src.generation) return Eligibility::Generation_Mismatch;
        if (!src.serial || src.serial == ~0ull) return Eligibility::Serial_Not_Adjacent;
        if (!display_updates.Closed()) return Eligibility::Display_Updates_Open;
        if (!detail::Valid_Source_Alpha(alpha)) return Eligibility::Invalid_Alpha;
        if (src.offer || src.world.before || src.world.through ||
            src.begins != 1 || src.ends != 0 || detail::Source_Scope_Contaminated(src))
            return Eligibility::Scope_Contaminated;

        src.Start_World(alpha);
        if (!src.offer || !src.world.before || src.world.through)
            return Eligibility::Scope_Not_Open;

        open = true;
        recorded = false;
        poisoned = false;
        error = Eligibility::Ok;
        source_tape_id = reinterpret_cast<std::uintptr_t>(&src);
        device_id = reinterpret_cast<std::uintptr_t>(src.device);
        world_before_id = reinterpret_cast<std::uintptr_t>(src.world.before);
        before_used = src.used;
        before_optional = src.optional_used;
        before_adopted = src.adopted;
        before_count = src.count;
        before_draws = src.draws;
        before_meshes = src.meshes;
        before_other = src.legacy_meshes;
        generation = src.generation;
        serial = src.serial;
        revision = src.revision;
        frame = src.frame;
        controls = src.controls;
        source_alpha = alpha;
        return Eligibility::Ok;
    }

    // Compile-time gated: ONLY registered concrete draw types may be recorded.
    template<class Draw>
    requires is_approved_draw_v<Draw>
    Eligibility Record(Tape& src, Draw&& draw) noexcept {
        if (!open) return Eligibility::Scope_Not_Open;
        if (reinterpret_cast<std::uintptr_t>(&src) != source_tape_id)
            return Eligibility::Source_Mismatch;
        if (poisoned) return error;
        if (recorded) return Fail(Eligibility::Duplicate_Record);
        if (!src.offer || src.world.through ||
            reinterpret_cast<std::uintptr_t>(src.world.before) != world_before_id ||
            src.begins != 1 || src.ends != 0 || detail::Source_Scope_Contaminated(src))
            return Fail(Eligibility::Scope_Contaminated);
        if (!display_updates.Closed()) return Fail(Eligibility::Display_Updates_Open);
        if (src.revision != revision || src.revision != resource_revision)
            return Fail(Eligibility::Resource_Revision_Changed);
        if (reinterpret_cast<std::uintptr_t>(src.device) != device_id)
            return Fail(Eligibility::Device_Mismatch);
        if (src.generation != generation) return Fail(Eligibility::Generation_Mismatch);
        if (src.frame != frame) return Fail(Eligibility::Frame_Mismatch);
        if (src.serial != serial) return Fail(Eligibility::Serial_Not_Adjacent);
        if ((src.controls ^ controls) & ~63u) return Fail(Eligibility::Fp_Controls_Mismatch);

        // Reject any arbitrary/unregistered command pushed after Begin().
        if (src.count != before_count || src.draws != before_draws ||
            src.meshes != before_meshes || src.legacy_meshes != before_other ||
            src.used != before_used || src.optional_used != before_optional ||
            src.adopted != before_adopted)
            return Fail(Eligibility::Chain_Not_Empty);

        if (const auto valid = draw.Validate(); !Eligible(valid))
            return Fail(valid);
        if (draw.base_alpha != source_alpha || src.world.alpha != source_alpha)
            return Fail(Eligibility::Alpha_Mismatch);

        if (!detail::Static_Geometry(draw.mesh,src.device))
            return Fail(Eligibility::Geometry_Not_Pinned);
        std::shared_ptr<const Isolated_Mesh_Draw> anchor;
        try {
            anchor=std::make_shared<const Isolated_Mesh_Draw>(std::forward<Draw>(draw));
        } catch (const std::bad_alloc&) {
            return Fail(Eligibility::Storage_Exhausted);
        }
        const std::size_t aligned_before = (before_used + 15u) & ~std::size_t(15);
        auto* stored = src.Store("DrawMesh",detail::Registered_Command(anchor));
        if (!stored) return Fail(Eligibility::Storage_Exhausted);

        if (src.count != before_count + 1 || src.draws != before_draws + 1 ||
            src.meshes != before_meshes + 1 || src.legacy_meshes != before_other ||
            src.begins != 1 || src.ends != 0 || src.malformed ||
            src.optional_used != before_optional || src.adopted != before_adopted ||
            src.used <= aligned_before)
            return Fail(Eligibility::Chain_Node_Mismatch);

        lease = anchor;
        payload_id = reinterpret_cast<std::uintptr_t>(stored);
        payload_size = sizeof(*stored);
        item_size = src.used - aligned_before;
        world_bytes = src.used - before_used;
        recorded = true;
        return Eligibility::Ok;
    }

    // Explicitly reject any unapproved draw type at compile time.
    template<class Draw>
    requires (!is_approved_draw_v<Draw>)
    Eligibility Record(Tape&, Draw&&) = delete;

    Eligibility Close(Tape& src, Isolated_Sample_Token& out_token) noexcept {
        out_token = {};
        if (!open) return Eligibility::Scope_Not_Open;
        if (reinterpret_cast<std::uintptr_t>(&src) != source_tape_id)
            return Eligibility::Source_Mismatch;

        open = false;
        const bool was_open = src.offer;
        if (was_open) src.Close_World();

        if (poisoned) return error;
        if (!was_open) return Eligibility::Scope_Not_Open;
        if (!recorded) {
            return src.world.count ? Eligibility::Unregistered_Command
                                   : Eligibility::Empty_World_Scope;
        }
        if (detail::Source_Scope_Contaminated(src) || src.begins != 1 || src.ends != 0)
            return Eligibility::Scope_Contaminated;
        if (!display_updates.Closed()) return Eligibility::Display_Updates_Open;
        if (src.revision != revision || src.revision != resource_revision)
            return Eligibility::Resource_Revision_Changed;
        if (reinterpret_cast<std::uintptr_t>(src.device) != device_id)
            return Eligibility::Device_Mismatch;
        if (src.generation != generation) return Eligibility::Generation_Mismatch;
        if (src.frame != frame) return Eligibility::Frame_Mismatch;
        if (src.serial != serial) return Eligibility::Serial_Not_Adjacent;
        if ((src.controls ^ controls) & ~63u) return Eligibility::Fp_Controls_Mismatch;

        // Prove the closed world interval contains ONLY our single registered
        // command node in Tape::storage with zero extra commands or side blocks.
        if (src.world.count != 1 || src.world.draws != 1 ||
            src.world.meshes != 1 || src.world.other != 0 ||
            src.world_bytes != world_bytes)
            return Eligibility::Chain_Extra_Commands;
        if (src.world_optional != 0 || src.world_upload != 0 ||
            src.world.packed.ops != 0 || src.world.packed.draws != 0 ||
            src.world.packed.capacity != 0 || src.world.packed.states != 0 ||
            src.world.packed.state_fallback != 0)
            return Eligibility::Scope_Contaminated;
        if (!src.world.before || !src.world.through ||
            reinterpret_cast<std::uintptr_t>(src.world.before) != world_before_id ||
            src.world.through == src.world.before ||
            !src.Last_Reservation(src.world.through, item_size))
            return Eligibility::Chain_Node_Mismatch;

        const auto node_addr = reinterpret_cast<std::uintptr_t>(src.world.through);
        if (!(node_addr < payload_id &&
              payload_id - node_addr <= item_size &&
              payload_size <= item_size - (payload_id - node_addr)))
            return Eligibility::Chain_Node_Mismatch;

        if (src.world.alpha != source_alpha) return Eligibility::Alpha_Mismatch;

        auto pinned = lease.lock();
        if (!pinned) return Eligibility::Source_Lifetime_Expired;

        out_token.lease = lease;
        out_token.source_tape_id = source_tape_id;
        out_token.device_id = device_id;
        out_token.world_before_id = world_before_id;
        out_token.command_node_id = node_addr;
        out_token.world_bytes = world_bytes;
        out_token.generation = generation;
        out_token.source_serial = serial;
        out_token.revision = revision;
        out_token.frame = frame;
        out_token.controls = controls;
        out_token.source_alpha = source_alpha;
        out_token.sealed = true;
        return Eligibility::Ok;
    }
};

// Only Prepare can associate a live source token with a destination.
class Isolated_Sample_Plan {
    friend Eligibility Prepare_Isolated_Sample(const Tape&,const Tape&,const Tape::Slice&,
        const Isolated_Sample_Token&,float,Isolated_Sample_Plan&) noexcept;
    friend Eligibility Validate_Playback(const Isolated_Sample_Plan&,const Tape::Playback&,
        IDirect3DDevice9*) noexcept;
    Isolated_Sample_Token token{};
    std::uintptr_t destination=0;
public:
    Tape::Slice slice{};
    float alpha=-1.f;
};

// Owner-side eligibility verification before enqueueing a sample command into
// `dst`. Checks scope, lifetime ownership, adjacency, actual chain, destination
// readiness, alpha bounds, command kind, and geometry pinning.
inline Eligibility Prepare_Isolated_Sample(
    const Tape& src,
    const Tape& dst,
    const Tape::Slice& slice,
    const Isolated_Sample_Token& token,
    float alpha,
    Isolated_Sample_Plan& out_plan) noexcept {
    out_plan = {};

    if (!token.Sealed()) return Eligibility::Unregistered_Command;
    if (!token.Lease_Alive()) return Eligibility::Source_Lifetime_Expired;

    // Source scope & primary ownership checks.
    if (src.source || src.view_source || src.endpoint_only)
        return Eligibility::Source_Not_Primary;
    if (reinterpret_cast<std::uintptr_t>(&src) != token.Source_Tape_Id())
        return Eligibility::Source_Mismatch;
    if (src.offer || detail::Source_Scope_Contaminated(src))
        return Eligibility::Scope_Contaminated;
    if (src.begins != 1 || src.ends != 1 || !src.result.thread ||
        src.result.errors || !src.draws || src.result.samples != src.draws)
        return Eligibility::Source_Incomplete;
    if (!display_updates.Closed()) return Eligibility::Display_Updates_Open;
    if (src.revision != token.Revision() || src.revision != resource_revision)
        return Eligibility::Resource_Revision_Changed;

    // Destination ownership & readiness checks.
    if (&dst == &src) return Eligibility::Destination_Self;
    if (dst.source != &src) return Eligibility::Destination_Missing_Owner;
    if (dst.view_source || dst.view_open || dst.endpoint_only || dst.endpoint_open ||
        dst.offer || dst.world.before || dst.world.through ||
        dst.body.open || dst.body.sampled || dst.uploaded || dst.rejected ||
        dst.malformed || dst.begins != 1 || dst.ends != 0 || dst.result.errors)
        return Eligibility::Destination_Invalid;

    // Device / generation / frame / serial adjacency / FP controls.
    if (!src.device || !slice.device || !dst.device ||
        src.device != slice.device || dst.device != slice.device ||
        reinterpret_cast<std::uintptr_t>(slice.device) != token.Device_Id())
        return Eligibility::Device_Mismatch;
    if (!token.Generation() || src.generation != token.Generation() ||
        slice.generation != token.Generation() || dst.generation != token.Generation())
        return Eligibility::Generation_Mismatch;
    if (src.frame != token.Frame() || slice.frame != token.Frame() || dst.frame != token.Frame())
        return Eligibility::Frame_Mismatch;
    if (!token.Source_Serial() || token.Source_Serial() == ~0ull ||
        src.serial != token.Source_Serial() || slice.serial != token.Source_Serial() ||
        dst.serial != token.Source_Serial() + 1)
        return Eligibility::Serial_Not_Adjacent;
    if (((src.controls ^ token.Controls()) & ~63u) ||
        ((slice.controls ^ token.Controls()) & ~63u) ||
        ((dst.controls ^ token.Controls()) & ~63u))
        return Eligibility::Fp_Controls_Mismatch;

    // Frozen slice scope & actual single-command chain checks.
    if (slice.whole || slice.world_first || slice.world_last)
        return Eligibility::Scope_Whole_Body;
    if (!slice.first || !slice.last || slice.first != slice.last || slice.draws != 1)
        return Eligibility::Chain_Node_Mismatch;
    if (reinterpret_cast<std::uintptr_t>(slice.first) != token.Command_Node_Id() ||
        reinterpret_cast<std::uintptr_t>(src.world.before) != token.World_Before_Id() ||
        reinterpret_cast<std::uintptr_t>(src.world.through) != token.Command_Node_Id())
        return Eligibility::Chain_Node_Mismatch;
    if (src.world.count != 1 || src.world.draws != 1 ||
        src.world.meshes != 1 || src.world.other != 0 ||
        src.world_bytes != token.World_Bytes())
        return Eligibility::Chain_Extra_Commands;
    if (src.world_optional != 0 || src.world_upload != 0 ||
        src.world.packed.ops != 0 || src.world.packed.draws != 0 ||
        src.world.packed.capacity != 0 || src.world.packed.states != 0 ||
        src.world.packed.state_fallback != 0)
        return Eligibility::Scope_Contaminated;

    // Alpha monotonicity & interpolation domain checks.
    if (!detail::Valid_Source_Alpha(token.Source_Alpha()) ||
        slice.original != token.Source_Alpha() || src.world.alpha != token.Source_Alpha())
        return Eligibility::Alpha_Mismatch;
    if (!detail::Valid_Sample_Alpha(slice.original, alpha))
        return Eligibility::Invalid_Alpha;

    out_plan.slice=slice;
    out_plan.token=token;
    out_plan.alpha=alpha;
    out_plan.destination=reinterpret_cast<std::uintptr_t>(&dst.result);
    return Eligibility::Ok;
}

// Worker checks use only the sealed slice and token, never the source
// header, actor thread-local state or mutable producer slots.
inline Eligibility Validate_Playback(const Isolated_Sample_Plan& plan,
                                     const Tape::Playback& out,IDirect3DDevice9* device) noexcept {
    if (!plan.token.Sealed()) return Eligibility::Unregistered_Command;
    if (!plan.token.Lease_Alive()) return Eligibility::Source_Lifetime_Expired;
    if (plan.destination!=reinterpret_cast<std::uintptr_t>(&out.result))
        return Eligibility::Destination_Invalid;
    if (Tape::Playback::In_Range() || sample_result != nullptr)
        return Eligibility::Nested_Sample;
    if (out.result.errors)
        return Eligibility::Destination_Invalid;

    const auto& slice = plan.slice;
    if (slice.whole || slice.world_first || slice.world_last)
        return Eligibility::Scope_Whole_Body;
    if (!slice.first || !slice.last || slice.first != slice.last || slice.draws != 1 ||
        reinterpret_cast<std::uintptr_t>(slice.first) != plan.token.Command_Node_Id())
        return Eligibility::Chain_Node_Mismatch;

    if (!device || !out.device || !slice.device ||
        device != out.device || slice.device != device ||
        reinterpret_cast<std::uintptr_t>(device) != plan.token.Device_Id())
        return Eligibility::Device_Mismatch;
    if (!plan.token.Generation() || slice.generation != plan.token.Generation() ||
        out.generation != plan.token.Generation())
        return Eligibility::Generation_Mismatch;
    if (slice.frame != plan.token.Frame() || out.frame != plan.token.Frame())
        return Eligibility::Frame_Mismatch;
    if (!plan.token.Source_Serial() || plan.token.Source_Serial() == ~0ull ||
        slice.serial != plan.token.Source_Serial() || out.serial != plan.token.Source_Serial() + 1)
        return Eligibility::Serial_Not_Adjacent;
    if (((slice.controls ^ plan.token.Controls()) & ~63u) ||
        ((slice.controls ^ out.controls) & ~63u))
        return Eligibility::Fp_Controls_Mismatch;

    if (!detail::Valid_Source_Alpha(plan.token.Source_Alpha()) ||
        slice.original != plan.token.Source_Alpha())
        return Eligibility::Alpha_Mismatch;
    if (!detail::Valid_Sample_Alpha(slice.original, plan.alpha))
        return Eligibility::Invalid_Alpha;

    return Eligibility::Ok;
}

// Invokes `callback(out, device, plan.slice, plan.alpha)` ONLY if every
// playback invariant holds (including live source-arena ownership lease).
// Does not bind or restore render targets; target scoping stays with caller.
template<class Callback>
inline HRESULT Invoke_Isolated_Sample(
    const Isolated_Sample_Plan& plan,
    Tape::Playback& out,
    IDirect3DDevice9* device,
    Callback&& callback,
    Eligibility* status = nullptr) noexcept {
    const auto check=Validate_Playback(plan,out,device);
    if (status) *status = check;
    if (!Eligible(check)) return D3DERR_INVALIDCALL;
    return callback(out, device, plan.slice, plan.alpha);
}

inline HRESULT Execute_Isolated_Sample(
    const Isolated_Sample_Plan& plan,
    Tape::Playback& out,
    IDirect3DDevice9* device,
    Eligibility* status = nullptr) noexcept {
    return Invoke_Isolated_Sample(
        plan, out, device,
        [](Tape::Playback& playback, IDirect3DDevice9*, const Tape::Slice& slice, float alpha) noexcept {
            return playback.Resample(slice, alpha);
        },
        status);
}

} // namespace engine::graphics::frames::isolated_sample
