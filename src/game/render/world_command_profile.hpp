#pragma once
#include <string_view>

namespace engine::graphics::frames {
// Owner-only counts of committed logical commands. No method pointers or
// payloads survive the append. Classification never authorizes replay.
struct World_Command_Profile {
    unsigned mesh=0,primitive=0,other_draw=0,state=0,packed_state=0,packed_draw=0;
    unsigned target=0,clear=0,fill=0,stretch=0,vb=0,ib=0,movie=0,overlay=0,prepare=0,unknown=0;
    unsigned external=0;

    // Packed overlay operations have their own producer counters. Snapshot
    // both endpoints so a later HUD pass cannot change the world totals.
    explicit World_Command_Profile(unsigned hud_ops=0,unsigned hud_draws=0) noexcept :
        packed_state(hud_ops-hud_draws),packed_draw(hud_draws) {}
    void Close(unsigned ops,unsigned draws,unsigned states,unsigned hud_ops,unsigned hud_draws) noexcept {
        packed_state=states+(ops-draws)+(hud_ops-hud_draws-packed_state);
        packed_draw=draws+(hud_draws-packed_draw);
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
        else if (name=="PrepareSky" || name=="PrepareEndpoints" || name=="ClassifyNextView") ++prepare;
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
