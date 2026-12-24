#include <stdexcept>
#include "diagnostic_overlays.hpp"
#include "render_pointer_vectors.hpp"
#include "game/leaf/leaf_cw/leaf_api_cw.hpp"
#include "game/leaf/leaf_wb/leaf_api_wb.hpp"
namespace engine::ui {
namespace {
struct Owners {
    Diagnostic_Overlay Network{},Profile{};
    bool Busy[2]{};
    Owners(){Install_Render_Pointer_Vector(&Network.Lines);Install_Render_Pointer_Vector(&Profile.Lines);Network.Rate=28800;Profile.Last_Update=0;}
    // Match recovered static cleanup: rows are owned by the earlier disable path,
    // fonts by Font_Manager. Never call a scene/font singleton during static exit.
    ~Owners(){Destroy_Render_Pointer_Vector(&Profile.Lines);Destroy_Render_Pointer_Vector(&Network.Lines);}
};
Owners& State(){static Owners owners;return owners;}
struct Mutation {
    bool& Busy;
    explicit Mutation(Diagnostic_Overlay_Kind kind):Busy(State().Busy[kind==Diagnostic_Overlay_Kind::Network?0:1]){if(Busy)throw std::logic_error("Diagnostic overlay cleanup reentry");Busy=true;}
    ~Mutation(){Busy=false;}
};
Diagnostic_Overlay* Select(Diagnostic_Overlay_Kind kind){return kind==Diagnostic_Overlay_Kind::Network?&State().Network:&State().Profile;}
}
Diagnostic_Overlay* Network_Diagnostic_Overlay(){return &State().Network;}
Diagnostic_Overlay* Profile_Diagnostic_Overlay(){return &State().Profile;}
void Release_Diagnostic_Overlay_Storage(Diagnostic_Overlay_Kind kind){Mutation guard(kind);Destroy_Render_Pointer_Vector(&Select(kind)->Lines);}
void Shutdown_Diagnostic_Overlay(Diagnostic_Overlay_Kind kind){
    Mutation guard(kind);auto* state=Select(kind);
    if(kind==Diagnostic_Overlay_Kind::Network)leaf::Set_Text_Overlay_Enabled_CW(state,0);
    else leaf::Enable_Font_Items_WB(state,0);
    Destroy_Render_Pointer_Vector(&state->Lines);
    state->Font=nullptr;state->Used=0;
    if(kind==Diagnostic_Overlay_Kind::Network)state->Rate=28800;else state->Last_Update=0;
}
}
