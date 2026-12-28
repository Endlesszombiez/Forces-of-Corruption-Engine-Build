#include "enhancements.hpp"
#include "model_viewer.hpp"
#include "mod_menu.hpp"
#include "game/render/vulkan_display.hpp"
#include "game/render/unit_models.hpp"
#include "game/application/runtime.hpp"

namespace engine::ui::enhancements {
Panel panel;

void Open() {
    panel = {};
    panel.Open = true;
    panel.Draft = settings::Applied();
}

void Ask_Restart(const restart::Mod* mod) {
    panel = {};
    panel.Open = true;
    panel.Screen = Page::Restart;
    panel.Focus = Cancel;
    if (mod) panel.Mod = *mod;
}

void Ask_Jump(hyper_jump::Offer offer) {
    panel = {};
    panel.Open = true;
    panel.Screen = Page::Jump;
    panel.Focus = Cancel;
    panel.Jump = std::move(offer);
}

bool Is_Open() { return panel.Open; }
void Close() { viewer.Release(); panel = {}; }

namespace {
void Scroll_By(int step) {
    panel.Scroll = std::clamp(panel.Scroll + step, 0, std::max(0, Count - Rows));
    panel.Focus = panel.Pressed = None;
    panel.Dirty = true;
}

void Activate(int action) {
    if (!panel.Selectable(action)) return;
    panel.Dirty = true;
    panel.Failed = false;
    if (action>Fit) {
        const int row=Panel::AdjustRow(action);
        int& value=row==FilterRow?panel.Draft.Filtering:panel.Draft.Samples;
        const bool more=action==Panel::Adjust(row,Larger);
        value=more ? (value?value*2:2) : (value==2?0:value/2);
        panel.Focus=row;
        return;
    }
    switch (action) {
    case View: viewer.Open(); panel.Screen = Page::Viewer; panel.Focus = None; break;
    case Guide: panel.Screen = Page::Readme; panel.Focus = None; break;
    case Master: panel.Draft.Master = !panel.Draft.Master; break;
    case Defaults: panel.Draft = {}; break;
    case Cancel: Close(); break;
    case Apply: {
        const bool restart = graphics::Restart_Required(panel.Draft);
        if (panel.Draft != settings::Applied() && !settings::Apply(panel.Draft)) {
            panel.Failed = true;
            break;
        }
        graphics::units::Prepare_Folders();
        if (restart) Ask_Restart();
        else Close();
        break;
    }
    case Smaller: case Larger:
        panel.Draft.ScalePercent += (action == Larger ? 1 : -1) * settings::Preferences::ScaleStep;
        panel.Focus = ScalingRow;
        break;
    case Up: Scroll_By(-1); break;
    case Down: Scroll_By(1); break;
    default:
        auto& value = panel.Draft.Selected[action - First];
        value = !value;
    }
}

void Move_Focus(int step) {
    auto& focus = panel.Focus;
    if (focus > Fit) focus=Panel::AdjustRow(focus);
    if (focus == Guide) focus = HDRow;
    if (focus == View) focus = ViewerRow;
    if (focus == Smaller || focus == Larger) focus = ScalingRow;
    if (focus == None) focus = step > 0 ? Apply : Master;
    do { focus = (focus + step + Apply + 1) % (Apply + 1); } while (!panel.Selectable(focus));
    if (focus >= First && focus < Defaults)
        panel.Scroll = std::clamp(panel.Scroll, focus - First - Rows + 1, focus - First);
    panel.Dirty = true;
}
}

bool Handle_Input(HWND window, UINT message, WPARAM key, LPARAM point) {
    if (message == WM_KILLFOCUS || message == WM_CANCELMODE) { panel.Pressed = None; viewer.Drag = 0; }
    const bool mouse = message >= WM_MOUSEFIRST && message <= WM_MOUSELAST;
    if (!mouse && message != WM_KEYDOWN && message != WM_KEYUP && message != WM_CHAR) return false;
    if (!application::Current().Input_Enabled) return true;
    if (panel.Screen == Page::Jump || panel.Screen == Page::Restart) {
        // Never accept input queued before the confirmation was drawn.
        const bool shown = panel.Screen == Page::Jump ? panel.JumpShown : panel.RestartShown;
        if (!shown && !(message == WM_KEYDOWN && key == VK_ESCAPE)) return true;
        auto finish = [](int action) {
            if (panel.Screen == Page::Jump) {
                if (action == Apply) hyper_jump::Confirm(panel.Jump);
            } else if (panel.Mod) {
                if (!restart::Choose(*panel.Mod,action==Apply)) {
                    panel.Failed = panel.Dirty = true;
                    panel.Pressed = None;
                    return;
                }
                if (action==Cancel) mods::Back();
            } else if (action==Apply) restart::Request();
            Close();
        };
        if (message == WM_KEYDOWN && !(point & 0x40000000)) {
            if (key == VK_ESCAPE) Close();
            else if (key == VK_TAB || key == VK_LEFT || key == VK_RIGHT) {
                panel.Focus = panel.Focus == Cancel ? Apply : Cancel;
                panel.Dirty = true;
            } else if (key == VK_RETURN && panel.Focus != None) finish(panel.Focus);
        } else if (mouse) {
            RECT bounds{};
            if (!GetClientRect(window,&bounds) || bounds.right<=0 || bounds.bottom<=0) return true;
            const Layout layout(float(bounds.right),float(bounds.bottom));
            float x = (short(LOWORD(point))-layout.X)/layout.Scale;
            float y = (short(HIWORD(point))-layout.Y)/layout.Scale;
            int action = JumpBox.Contains(x,y) ? Apply : StayBox.Contains(x,y) ? Cancel : None;
            if (message == WM_LBUTTONDOWN) panel.Pressed = action;
            if (message == WM_LBUTTONUP) {
                if (action != None && panel.Pressed == action) finish(action);
                else panel.Pressed = None;
            }
        }
        return true;
    }
    if (panel.Screen != Page::Options) {
        RECT bounds{};
        if (!GetClientRect(window,&bounds) || bounds.right<=0 || bounds.bottom<=0) return true;
        const Layout layout(float(bounds.right),float(bounds.bottom));
        POINT cursor{short(LOWORD(point)),short(HIWORD(point))};
        if (message == WM_MOUSEWHEEL) ScreenToClient(window,&cursor);
        float x=(cursor.x-layout.X)/layout.Scale, y=(cursor.y-layout.Y)/layout.Scale;
        if ((message==WM_KEYDOWN && key==VK_ESCAPE && !(point&0x40000000)) ||
            (message==WM_LBUTTONDOWN && BackBox.Contains(x,y))) {
            viewer.Release();
            panel.Screen=Page::Options;
            panel.Focus=panel.Pressed=None;
            panel.Dirty=true;
        } else if (panel.Screen==Page::Viewer) viewer.Input(message,key,x,y);
        return true;
    }
    if (message == WM_KEYDOWN) {
        if (point & 0x40000000) return true;
        switch (key) {
        case VK_ESCAPE: Close(); break;
        case VK_TAB: Move_Focus(GetKeyState(VK_SHIFT) < 0 ? -1 : 1); break;
        case VK_LEFT: case VK_RIGHT:
            if (key == VK_RIGHT && panel.Focus == ViewerRow && panel.Selectable(View)) Activate(View);
            else if (key == VK_RIGHT && panel.Focus == HDRow) Activate(Guide);
            else if (panel.Focus==FilterRow || panel.Focus==AARow)
                Activate(Panel::Adjust(panel.Focus,key==VK_LEFT?Smaller:Larger));
            else if (panel.Focus == ScalingRow && panel.Draft.Enabled(settings::Feature::UI_Scaling))
                Activate(key == VK_LEFT ? Smaller : Larger);
            else Move_Focus(key == VK_LEFT ? -1 : 1);
            break;
        case VK_F1: Activate(Guide); break;
        case VK_DOWN: Move_Focus(1); break;
        case VK_UP: Move_Focus(-1); break;
        case VK_RETURN: case VK_SPACE: Activate(panel.Focus); break;
        case VK_NEXT: Scroll_By(Rows); break;
        case VK_PRIOR: Scroll_By(-Rows); break;
        }
    } else if (message == WM_MOUSEWHEEL) {
        Scroll_By(GET_WHEEL_DELTA_WPARAM(key) > 0 ? -1 : 1);
    } else if (mouse) {
        RECT rect{};
        if (!GetClientRect(window, &rect) || rect.right <= 0 || rect.bottom <= 0) return true;
        const Layout layout(static_cast<float>(rect.right), static_cast<float>(rect.bottom));
        int action = panel.Hit((static_cast<short>(LOWORD(point)) - layout.X) / layout.Scale,
                               (static_cast<short>(HIWORD(point)) - layout.Y) / layout.Scale);
        if (!panel.Selectable(action)) action = None;
        if (panel.Focus != action) { panel.Focus = action; panel.Dirty = true; }
        if (message == WM_LBUTTONDOWN || message == WM_LBUTTONDBLCLK) panel.Pressed = action;
        if (message == WM_LBUTTONUP) {
            const int pressed = panel.Pressed;
            panel.Pressed = None;
            if (action == pressed) Activate(action);
        }
    }
    return true;
}
}
