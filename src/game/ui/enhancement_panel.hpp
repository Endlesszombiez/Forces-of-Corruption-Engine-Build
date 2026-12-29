#pragma once
#include "game/profile/enhancements.hpp"
#include <algorithm>
#include <optional>
#include "game/application/restart.hpp"
#include "game/events/hyper_jump.hpp"

namespace engine::ui::enhancements {
namespace settings = engine::enhancements;
inline constexpr int Width = 900, Height = 640, Rows = 6, RowHeight = 62, ListTop = 186;
inline constexpr int Count = static_cast<int>(settings::Catalog.size());
enum Action { None = -1, Master, First, Defaults = First + Count, Cancel, Apply, Up, Down, Smaller, Larger, View, Guide, Back, Fit };
enum class Page { Options, Viewer, Readme, Jump, Restart };
inline constexpr int ViewerRow = First + static_cast<int>(settings::Feature::Model_Viewer);
inline constexpr int HDRow = First + static_cast<int>(settings::Feature::HD_Art);
inline constexpr int ScalingRow = First + static_cast<int>(settings::Feature::UI_Scaling);
inline constexpr int FilterRow = First + static_cast<int>(settings::Feature::Filtering);
inline constexpr int AARow = First + static_cast<int>(settings::Feature::Antialiasing);
inline bool Adjustable(int row) { return row==ScalingRow || row==FilterRow || row==AARow; }
struct Box {
    int X, Y, W, H;
    bool Contains(float x, float y) const { return x >= X && x < X + W && y >= Y && y < Y + H; }
};
inline constexpr Box StayBox{147,444,270,48}, JumpBox{483,444,270,48};
inline constexpr Box MasterBox{30, 96, 840, 74}, ResetBox{30, 579, 184, 40},
    CancelBox{585, 579, 125, 40}, ApplyBox{724, 579, 146, 40},
    UpBox{845, ListTop, 28, 36}, DownBox{845, ListTop + Rows * RowHeight - 36, 28, 36};
inline Box Row(int index) { return {30, ListTop + index * RowHeight, Count > Rows ? 802 : 840, RowHeight}; }
inline constexpr Box BackBox{748,25,122,40}, FitBox{736,580,134,38}, StageBox{283,110,587,450};
inline Box MoreBox(Box row) { return {row.X+row.W-262,row.Y+13,105,36}; }
inline Box ScaleButton(Box row, int id) {
    return {row.X + row.W - (id == Smaller ? 269 : 181), row.Y + 14, 32, 34};
}
struct Layout {
    float Scale, X, Y;
    Layout(float width, float height) : Scale(.92f * std::min(width / Width, height / Height)),
        X((width - Width * Scale) / 2), Y((height - Height * Scale) / 2) {}
};
struct Panel {
    hyper_jump::Offer Jump{};
    bool JumpShown = false, RestartShown = false;
    std::optional<restart::Mod> Mod;
    settings::Preferences Draft;
    Page Screen = Page::Options;
    bool Open = false, Dirty = true, Failed = false;
    int Focus = None, Pressed = None, Scroll = 0;
    // Separate button identities allow several adjustable rows in one viewport.
    static int Adjust(int row,int direction) { return Fit+1+2*(row-First)+(direction==Larger); }
    static int AdjustRow(int action) { return First+(action-Fit-1)/2; }
    bool Selectable(int action) const {
        if (action>Fit) {
            const auto row=AdjustRow(action);
            const bool more=action==Adjust(row,Larger);
            if(row==FilterRow) return Draft.Enabled(settings::Feature::Filtering) && (more?Draft.Filtering<16:Draft.Filtering>4);
            if(row==AARow) return Draft.Enabled(settings::Feature::Antialiasing) && (more?Draft.Samples<8:Draft.Samples>0);
            return false;
        }
        if (action == View) return Draft.Enabled(settings::Feature::Model_Viewer) && settings::Enabled(settings::Feature::Model_Viewer);
        if (action == Guide) return true;
        if (action >= First && action < Defaults)
            return Draft.Selectable(settings::Catalog[action - First].Id);
        if (action == Smaller || action == Larger)
            return Draft.Enabled(settings::Feature::UI_Scaling) && (action == Smaller
                ? Draft.ScalePercent > settings::Preferences::MinScale
                : Draft.ScalePercent < settings::Preferences::MaxScale);
        if (action == Up) return Scroll > 0;
        if (action == Down) return Scroll + Rows < Count;
        return action == Master || action == Defaults || action == Cancel || action == Apply;
    }
    int Hit(float x, float y) const {
        if (MasterBox.Contains(x, y)) return Master;
        if (ResetBox.Contains(x, y)) return Defaults;
        if (CancelBox.Contains(x, y)) return Cancel;
        if (ApplyBox.Contains(x, y)) return Apply;
        if (Count > Rows && UpBox.Contains(x, y)) return Up;
        if (Count > Rows && DownBox.Contains(x, y)) return Down;
        for (int i = 0; i < Rows && Scroll + i < Count; ++i)
            if (Row(i).Contains(x, y)) {
                if (MoreBox(Row(i)).Contains(x,y)) {
                    if (First + Scroll + i == ViewerRow && Selectable(View)) return View;
                    if (First + Scroll + i == HDRow) return Guide;
                }
                const int row=First+Scroll+i;
                if (Adjustable(row) && Draft.Enabled(settings::Catalog[row-First].Id)) {
                    for (int id : {Smaller, Larger})
                        if (ScaleButton(Row(i), id).Contains(x,y)) return row==ScalingRow ? id : Adjust(row,id);
                }
                return First + Scroll + i;
            }
        return None;
    }
};
extern Panel panel;
}
