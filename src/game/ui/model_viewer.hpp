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
    unsigned Triangles=0;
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
extern Viewer viewer;
}
