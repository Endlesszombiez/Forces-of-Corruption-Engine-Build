#pragma once
#include "game/render/scene2d.hpp"
#include <cstdint>
namespace engine::ui {
// Accessed on the engine startup/render thread, like the original scene lists.
void* Primary_UI_Scene_Pointer() noexcept;
void* Overlay_UI_Scene_Pointer() noexcept;
void* Movie_UI_Scene_Pointer() noexcept;
template<class T=void*> T Primary_UI_Scene() noexcept {return reinterpret_cast<T>(Primary_UI_Scene_Pointer());}
template<class T=void*> T Overlay_UI_Scene() noexcept {return reinterpret_cast<T>(Overlay_UI_Scene_Pointer());}
template<class T=void*> T Movie_UI_Scene() noexcept {return reinterpret_cast<T>(Movie_UI_Scene_Pointer());}
void* Tooltip_Scene_For(const void* tooltip) noexcept;
void Release_UI_Overlay();
void Clear_UI_Scene_Bindings() noexcept;
// One modal borrower binds its detach callback while the primary scene is live.
void Bind_UI_Modal_Borrower(void* scene,void (*detach)()) noexcept;
void Release_UI_Primary();
// Process-lifetime preview controls; names inferred from the recovered branches.
struct Splash_Control_State {std::uint8_t Requested=0,Active=0,Create_After_Frame=0;};
Splash_Control_State& Splash_Control() noexcept;
void* Splash_Rectangle() noexcept;
// Constructs and attaches a full-screen rectangle; publication follows insertion.
void Create_Splash_Rectangle(void* texture);
void Release_Splash_Rectangle();
// A scene may delete its primitives directly;clear only the matching borrower.
void Forget_Splash_Rectangle(void*) noexcept;
// detach_primary runs with primary still live, after overlay and borrowers clear.
void Shutdown_UI_Scenes(void (*detach_primary)()=nullptr);
// A duplicate scope acquires nothing. Only this generation can bind or roll back.
class UI_Scene_Startup {
public:
 explicit UI_Scene_Startup(void (*detach_primary)()=nullptr);
 ~UI_Scene_Startup();
 UI_Scene_Startup(const UI_Scene_Startup&)=delete;
 UI_Scene_Startup& operator=(const UI_Scene_Startup&)=delete;
 bool Acquired() const noexcept;
 void Bind_Borrowers(const void* global_tooltip) noexcept;
 // Transitional write-only mirror for the still-held map-preview routine.
 // The caller supplies image storage; native ownership never reads this slot.
 void Bind_Legacy_Primary(void** slot) noexcept;
 void Commit() noexcept {committed_=true;}
private:
 std::uint64_t generation_=0;
 bool committed_=false;
 void (*detach_primary_)();
};
// Complete native layer-zero insertion used by migrated production callers.
void Append_UI_Primitive(void* scene,void* primitive);
void Insert_UI_Primitive_After(void* scene,void* primitive,void* after);
}
