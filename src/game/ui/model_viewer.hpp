#pragma once
#include "enhancement_panel.hpp"
#include <windows.h>
#include <vector>

namespace engine::ui::enhancements {
struct Viewer {
    static constexpr int Rows=11;
    std::vector<std::string> Names, Results;
    std::string Query;
    int Index=0, Top=0, Drag=0;
    float X=0,Y=0, Yaw=1.02f, Pitch=-.48f, Zoom=1, PanX=0, PanY=0;
    bool HD=false, Drawn=false, Pending=false;
    unsigned Triangles=0, Attached=0;
    bool Materials=true, AllowHD=true, Assemble=false, Playing=false;
    int Level=-1, Highest=-1, Clip=-1, Team=0;
    std::string Report;
    std::vector<std::string> Animations;
    void Option(int index);
    void Open();
    void Filter();
    void Select(int index);
    void Reset();
    void Load();
    void Drop_Depth();
    void Input(UINT message, WPARAM key, float x, float y);
    void Draw(const Layout&, float left, float top);
    void Release();
};
inline constexpr Box ViewerControl(int i) {return {26+i*118,577,112,38};}
extern Viewer viewer;
}
