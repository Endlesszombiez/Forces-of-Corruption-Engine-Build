#pragma once
#include <cstddef>
#include <string_view>

namespace engine::graphics::frames {
// Owner-only counts of committed logical commands. No method pointers or
// payloads survive the append. Classification never authorizes replay.
struct World_Command_Profile {
    unsigned mesh=0,primitive=0,other_draw=0,state=0,packed_state=0,packed_draw=0;
    unsigned target=0,clear=0,fill=0,stretch=0,vb=0,ib=0,movie=0,overlay=0,prepare=0,unknown=0;
    unsigned external=0;

    unsigned long long serial,generation;
    unsigned commands,draws;
    std::size_t external_bytes;
    bool recording=true,closed=false,offered=false;

    // The diagnostic interval starts before any reuse decision. Snapshot
    // logical cursors only, including overlay operations that bypass Store.
    template<class T> explicit World_Command_Profile(const T& t) noexcept :
        packed_state(States(t)),packed_draw(Draws(t)),serial(t.serial),generation(t.generation),
        commands(t.count),draws(t.draws),external_bytes(t.adopted) {}
    template<class T> static unsigned States(const T& t) noexcept {
        return t.packed.states+(t.packed.ops-t.packed.draws)+(t.result.overlay.recorded-t.result.overlay.draws);
    }
    template<class T> static unsigned Draws(const T& t) noexcept { return t.packed.draws+t.result.overlay.draws; }
    template<class T> bool Matches(const T& t) const noexcept { return serial==t.serial && generation==t.generation; }
    template<class T> void Close(const T& t) noexcept {
        recording=false;
        if (t.source || t.view_source || t.offer || t.malformed || t.begins!=1 || t.ends) return;
        packed_state=States(t)-packed_state;
        packed_draw=Draws(t)-packed_draw;
        commands=t.count-commands;
        draws=t.draws-draws;
        external_bytes=t.adopted-external_bytes;
        offered=t.world.before && t.world.through;
        closed=true;
    }
    void Record(const char* method,bool is_draw,bool is_mesh,bool adopted) noexcept {
        if (is_mesh) { ++mesh; return; }
        const std::string_view name(method);
        if (is_draw) {
            if (name=="DrawPrimitive" || name=="DrawIndexedPrimitive" ||
                name=="DrawPrimitiveUP" || name=="DrawIndexedPrimitiveUP") ++primitive;
            else ++other_draw;
        } else if (name=="UploadVertexBuffer" || name=="UploadIndexBuffer") {
            ++(name=="UploadVertexBuffer" ? vb : ib);
            external+=adopted;
        } else if (name=="SetRenderTarget" || name=="SetDepthStencilSurface") ++target;
        else if (name=="Clear") ++clear;
        else if (name=="ColorFill") ++fill;
        else if (name=="StretchRect") ++stretch;
        else if (name=="MovieUpload") ++movie;
        else if (name=="OverlayStream" || name=="OverlayUpload") ++overlay;
        else if (name=="SaveSceneEntry" || name=="PrepareSky" || name=="PrepareEndpoints" ||
                 name=="ClassifyNextView") ++prepare;
        else if (name=="SetRenderState" || name=="SetTexture" || name=="SetSamplerState" ||
                 name=="SetTextureStageState" || name=="SetStreamSource" || name=="SetIndices" ||
                 name=="SetFVF" || name=="SetVertexDeclaration" || name=="SetStreamSourceFreq" ||
                 name=="SetTransform" || name=="MultiplyTransform" || name=="SetViewport" ||
                 name=="SetScissorRect" || name=="SetMaterial" || name=="SetLight" || name=="LightEnable" ||
                 name=="SetVertexShader" || name=="SetPixelShader" ||
                 name=="SetVertexShaderConstantF" || name=="SetVertexShaderConstantI" ||
                 name=="SetVertexShaderConstantB" || name=="SetPixelShaderConstantF" ||
                 name=="SetPixelShaderConstantI" || name=="SetPixelShaderConstantB" ||
                 name=="SetClipPlane" || name=="SetClipStatus" || name=="SetPaletteEntries" ||
                 name=="SetCurrentTexturePalette" || name=="SetNPatchMode") ++state;
        else ++unknown;
    }
};
}
