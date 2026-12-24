#pragma once
namespace engine::ui {
// Distinct from the splash. The scene borrows this native rectangle.
void* Menu_Background() noexcept;
void Require_Menu_Background_Idle();
void Ensure_Menu_Background(void* (*loadTexture)());
void Create_Menu_Background(void* texture);
// Also resumes pending construction cleanup after a throwing resource release.
void Release_Menu_Background();
void Forget_Menu_Background(void*) noexcept;
// Covers tracked rectangles deleted directly by a scene or secondary base.
class Menu_Rectangle_Destruction {
public:explicit Menu_Rectangle_Destruction(void*);~Menu_Rectangle_Destruction();
 Menu_Rectangle_Destruction(const Menu_Rectangle_Destruction&)=delete;
private:bool Tracked=false,OwnsOperation=false;
};
// Public UI shutdown holds this across callbacks, after menu release. Only its
// explicit Delete_Primary call grants one nested scene-clear operation.
class Menu_UI_Operation {
public:Menu_UI_Operation();~Menu_UI_Operation();void Delete_Primary(void*);
 Menu_UI_Operation(const Menu_UI_Operation&)=delete;
};
class Menu_Scene_Clear {
public:explicit Menu_Scene_Clear(void*);~Menu_Scene_Clear();
 Menu_Scene_Clear(const Menu_Scene_Clear&)=delete;
private:bool Tracked=false,OwnsOperation=false;
};
}
